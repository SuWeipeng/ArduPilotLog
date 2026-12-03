#include "APLMcpServer.h"
#include "mainwindow.h"
#include "APLDataCache.h"
#include "APLRead.h"
#include "Dialog.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHostAddress>
#include <QJsonDocument>
#include <QMetaObject>
#include <QTimer>
#include <QUuid>
#include <QtMath>
#include <algorithm>
#include <cmath>

APL_LOGGING_CATEGORY(MCP_SERVER_LOG, "McpServerLog")

static const int kMaxHttpBodyBytes = 4 * 1024 * 1024; // 4 MB safety limit
static const int kAsyncTimeoutMs   = 120000;          // 2 min timeout for very large logs

APLMcpServer::APLMcpServer(MainWindow* mainWindow, QObject* parent)
    : QObject(parent)
    , _mainWindow(mainWindow)
    , _server(new QTcpServer(this))
    , _port(28765)
    , _sessionId(QUuid::createUuid().toString(QUuid::WithoutBraces))
    , _asyncBusy(false)
{
    connect(_server, &QTcpServer::newConnection, this, &APLMcpServer::_onNewConnection);
}

APLMcpServer::~APLMcpServer()
{
    stop();
}

bool APLMcpServer::start(int port, QString* errOut)
{
    if (_server->isListening()) {
        if (_port == port) {
            return true;
        }
        stop();
    }

    _port = (port >= 1024 && port <= 65535) ? port : 28765;
    if (!_server->listen(QHostAddress::LocalHost, static_cast<quint16>(_port))) {
        const QString err = _server->errorString();
        qCWarning(MCP_SERVER_LOG) << "Failed to start MCP server on 127.0.0.1:" << _port << "-" << err;
        if (errOut) {
            *errOut = err;
        }
        return false;
    }

    _port = _server->serverPort();
    qCDebug(MCP_SERVER_LOG) << "MCP server listening on" << endpointUrl();
    emit runningChanged(true);
    return true;
}

void APLMcpServer::stop()
{
    const bool wasRunning = _server->isListening();
    if (wasRunning) {
        _server->close();
    }
    const auto sockets = _buffers.keys();
    for (QTcpSocket* s : sockets) {
        if (s) {
            s->disconnectFromHost();
            s->deleteLater();
        }
    }
    _buffers.clear();
    _asyncBusy = false;
    if (wasRunning) {
        qCDebug(MCP_SERVER_LOG) << "MCP server stopped";
        emit runningChanged(false);
    }
}

bool APLMcpServer::isRunning() const
{
    return _server && _server->isListening();
}

QString APLMcpServer::endpointUrl() const
{
    return QStringLiteral("http://127.0.0.1:%1/mcp").arg(_port);
}

void APLMcpServer::_onNewConnection()
{
    while (_server->hasPendingConnections()) {
        QTcpSocket* socket = _server->nextPendingConnection();
        if (!socket) continue;
        _buffers.insert(socket, QByteArray());
        connect(socket, &QTcpSocket::readyRead, this, &APLMcpServer::_onReadyRead);
        connect(socket, &QTcpSocket::disconnected, this, &APLMcpServer::_onDisconnected);
    }
}

void APLMcpServer::_onDisconnected()
{
    QTcpSocket* socket = qobject_cast<QTcpSocket*>(sender());
    if (!socket) return;
    _buffers.remove(socket);
    socket->deleteLater();
}

void APLMcpServer::_onReadyRead()
{
    QTcpSocket* socket = qobject_cast<QTcpSocket*>(sender());
    if (!socket) return;

    QByteArray& buf = _buffers[socket];
    buf.append(socket->readAll());

    if (buf.size() > kMaxHttpBodyBytes + 65536) {
        _sendHttpResponse(socket, 413, "Payload Too Large", "application/json",
                          R"({"error":"Payload too large"})");
        buf.clear();
        socket->disconnectFromHost();
        return;
    }

    while (true) {
        HttpRequest req;
        bool badRequest = false;
        if (!_tryParseHttpRequest(buf, req, badRequest)) {
            if (badRequest) {
                _sendHttpResponse(socket, 400, "Bad Request", "application/json",
                                  R"({"error":"Malformed HTTP request"})");
                buf.clear();
                socket->disconnectFromHost();
            }
            break;
        }
        _handleHttpRequest(socket, req);
        // Stop draining if socket was closed or waiting on async operation
        if (!_buffers.contains(socket) || _asyncBusy) {
            break;
        }
    }
}

bool APLMcpServer::_tryParseHttpRequest(QByteArray& buffer, HttpRequest& req, bool& badRequest)
{
    badRequest = false;
    const int headerEnd = buffer.indexOf("\r\n\r\n");
    if (headerEnd < 0) {
        return false;
    }

    const QByteArray headerPart = buffer.left(headerEnd);
    const QList<QByteArray> lines = headerPart.split('\n');
    if (lines.isEmpty()) {
        badRequest = true;
        return false;
    }

    const QList<QByteArray> reqLine = lines[0].trimmed().split(' ');
    if (reqLine.size() < 2) {
        badRequest = true;
        return false;
    }
    req.method = QString::fromLatin1(reqLine[0]).toUpper();
    QString rawPath = QString::fromUtf8(reqLine[1]);
    const int qIdx = rawPath.indexOf('?');
    req.path = (qIdx >= 0) ? rawPath.left(qIdx) : rawPath;

    req.headers.clear();
    for (int i = 1; i < lines.size(); ++i) {
        const QByteArray line = lines[i].trimmed();
        const int colon = line.indexOf(':');
        if (colon > 0) {
            const QString key = QString::fromLatin1(line.left(colon)).trimmed().toLower();
            const QString val = QString::fromLatin1(line.mid(colon + 1)).trimmed();
            req.headers.insert(key, val);
        }
    }

    const int bodyStart = headerEnd + 4;
    const QString te = req.headers.value(QStringLiteral("transfer-encoding")).toLower();
    if (te.contains(QStringLiteral("chunked"))) {
        // Parse HTTP chunked transfer encoding
        QByteArray decoded;
        int pos = bodyStart;
        while (true) {
            const int crlf = buffer.indexOf("\r\n", pos);
            if (crlf < 0) return false; // need more bytes
            bool ok = false;
            const int chunkSize = buffer.mid(pos, crlf - pos).trimmed().toInt(&ok, 16);
            if (!ok || chunkSize < 0) {
                badRequest = true;
                return false;
            }
            pos = crlf + 2;
            if (chunkSize == 0) {
                if (buffer.size() < pos + 2) return false;
                pos += 2; // trailing \r\n
                req.body = decoded;
                buffer.remove(0, pos);
                return true;
            }
            if (decoded.size() + chunkSize > kMaxHttpBodyBytes) {
                badRequest = true;
                return false;
            }
            if (buffer.size() < pos + chunkSize + 2) return false;
            decoded.append(buffer.mid(pos, chunkSize));
            pos += chunkSize + 2;
        }
    }

    int contentLength = 0;
    if (req.headers.contains(QStringLiteral("content-length"))) {
        bool ok = false;
        contentLength = req.headers.value(QStringLiteral("content-length")).toInt(&ok);
        if (!ok || contentLength < 0 || contentLength > kMaxHttpBodyBytes) {
            badRequest = true;
            return false;
        }
    }

    if (buffer.size() < bodyStart + contentLength) {
        return false; // wait for full body
    }

    req.body = buffer.mid(bodyStart, contentLength);
    buffer.remove(0, bodyStart + contentLength);
    return true;
}

void APLMcpServer::_sendHttpResponse(QTcpSocket* socket, int statusCode, const QByteArray& statusText,
                                     const QByteArray& contentType, const QByteArray& body,
                                     const QString& sessionId)
{
    if (!socket || socket->state() != QAbstractSocket::ConnectedState) {
        return;
    }

    QByteArray resp;
    resp.append("HTTP/1.1 " + QByteArray::number(statusCode) + " " + statusText + "\r\n");
    resp.append("Access-Control-Allow-Origin: *\r\n");
    resp.append("Access-Control-Allow-Methods: GET, POST, DELETE, OPTIONS\r\n");
    resp.append("Access-Control-Allow-Headers: Content-Type, Accept, Mcp-Session-Id, MCP-Protocol-Version\r\n");
    resp.append("Access-Control-Expose-Headers: Mcp-Session-Id\r\n");
    if (!sessionId.isEmpty()) {
        resp.append("Mcp-Session-Id: " + sessionId.toUtf8() + "\r\n");
    }
    if (!contentType.isEmpty()) {
        resp.append("Content-Type: " + contentType + "\r\n");
    }
    resp.append("Content-Length: " + QByteArray::number(body.size()) + "\r\n");
    resp.append("Connection: keep-alive\r\n");
    resp.append("\r\n");
    resp.append(body);

    socket->write(resp);
    socket->flush();
}

void APLMcpServer::_sendJsonRpcResult(QTcpSocket* socket, const QJsonValue& id,
                                      const QJsonObject& result, const QString& sessionId)
{
    QJsonObject resp;
    resp.insert(QStringLiteral("jsonrpc"), QStringLiteral("2.0"));
    resp.insert(QStringLiteral("id"), id);
    resp.insert(QStringLiteral("result"), result);
    _sendHttpResponse(socket, 200, "OK", "application/json; charset=utf-8",
                      QJsonDocument(resp).toJson(QJsonDocument::Compact), sessionId);
}

void APLMcpServer::_sendJsonRpcError(QTcpSocket* socket, const QJsonValue& id,
                                     int code, const QString& message, const QString& sessionId)
{
    QJsonObject errObj;
    errObj.insert(QStringLiteral("code"), code);
    errObj.insert(QStringLiteral("message"), message);

    QJsonObject resp;
    resp.insert(QStringLiteral("jsonrpc"), QStringLiteral("2.0"));
    resp.insert(QStringLiteral("id"), id.isUndefined() ? QJsonValue(QJsonValue::Null) : id);
    resp.insert(QStringLiteral("error"), errObj);
    _sendHttpResponse(socket, 200, "OK", "application/json; charset=utf-8",
                      QJsonDocument(resp).toJson(QJsonDocument::Compact), sessionId);
}

void APLMcpServer::_handleHttpRequest(QTcpSocket* socket, const HttpRequest& req)
{
    if (req.method == QLatin1String("OPTIONS")) {
        _sendHttpResponse(socket, 204, "No Content", QByteArray(), QByteArray(), _sessionId);
        return;
    }

    if (req.method == QLatin1String("GET") && (req.path == QLatin1String("/health") || req.path == QLatin1String("/"))) {
        QJsonObject health = _collectStatusObject();
        health.insert(QStringLiteral("status"), QStringLiteral("ok"));
        health.insert(QStringLiteral("server"), QStringLiteral("ArduPilotLog"));
        health.insert(QStringLiteral("mcp_endpoint"), endpointUrl());
        _sendHttpResponse(socket, 200, "OK", "application/json; charset=utf-8",
                          QJsonDocument(health).toJson(QJsonDocument::Compact));
        return;
    }

    if (req.path != QLatin1String("/mcp")) {
        _sendHttpResponse(socket, 404, "Not Found", "application/json",
                          R"({"error":"Not Found. Use POST /mcp or GET /health."})");
        return;
    }

    if (req.method == QLatin1String("DELETE")) {
        _sendHttpResponse(socket, 200, "OK", "application/json",
                          R"({"status":"session_closed"})", _sessionId);
        return;
    }

    if (req.method == QLatin1String("GET")) {
        // Streamable HTTP spec: return 405 if server does not offer standalone GET SSE stream
        QByteArray resp = "HTTP/1.1 405 Method Not Allowed\r\n"
                          "Allow: POST, DELETE, OPTIONS\r\n"
                          "Content-Length: 0\r\n"
                          "Connection: keep-alive\r\n\r\n";
        socket->write(resp);
        socket->flush();
        return;
    }

    if (req.method != QLatin1String("POST")) {
        _sendHttpResponse(socket, 405, "Method Not Allowed", "application/json",
                          R"({"error":"Method Not Allowed"})");
        return;
    }

    QJsonParseError parseErr;
    QJsonDocument doc = QJsonDocument::fromJson(req.body, &parseErr);
    if (parseErr.error != QJsonParseError::NoError || !doc.isObject()) {
        _sendJsonRpcError(socket, QJsonValue(QJsonValue::Null), -32700,
                          QStringLiteral("Parse error: ") + parseErr.errorString(), _sessionId);
        return;
    }

    const QJsonObject rpc = doc.object();
    const QString method = rpc.value(QStringLiteral("method")).toString();
    const bool hasId = rpc.contains(QStringLiteral("id"));
    const QJsonValue id = rpc.value(QStringLiteral("id"));
    const QJsonObject params = rpc.value(QStringLiteral("params")).toObject();
    const QString sid = req.headers.value(QStringLiteral("mcp-session-id"), _sessionId);

    // JSON-RPC notifications have no "id" -> 202 Accepted per MCP Streamable HTTP spec
    if (!hasId || method.startsWith(QStringLiteral("notifications/"))) {
        _sendHttpResponse(socket, 202, "Accepted", QByteArray(), QByteArray(), sid);
        return;
    }

    qCDebug(MCP_SERVER_LOG) << "MCP RPC:" << method;

    if (method == QLatin1String("initialize")) {
        QString clientVer = params.value(QStringLiteral("protocolVersion")).toString();
        QString chosenVer = QStringLiteral("2025-03-26");
        if (clientVer == QLatin1String("2024-11-05") ||
            clientVer == QLatin1String("2025-03-26") ||
            clientVer == QLatin1String("2025-06-18")) {
            chosenVer = clientVer;
        }

        QJsonObject toolsCap;
        toolsCap.insert(QStringLiteral("listChanged"), false);
        QJsonObject caps;
        caps.insert(QStringLiteral("tools"), toolsCap);

        QJsonObject serverInfo;
        serverInfo.insert(QStringLiteral("name"), QStringLiteral("ArduPilotLog"));
        serverInfo.insert(QStringLiteral("version"), QStringLiteral("1.0.0"));

        QJsonObject result;
        result.insert(QStringLiteral("protocolVersion"), chosenVer);
        result.insert(QStringLiteral("capabilities"), caps);
        result.insert(QStringLiteral("serverInfo"), serverInfo);
        result.insert(QStringLiteral("instructions"),
                      QStringLiteral("ArduPilotLog local MCP server. "
                                     "Use this server directly for log loading, quick plotting, screenshots, parameter/event lookup, time-series summary, trimming, and SQLite/CSV export. "
                                     "If a companion Python analysis MCP server (such as PyTool) is also available and the user requests deep custom analysis (e.g., FFT/spectrum, filtering, system identification, or custom Python scripts), "
                                     "first check exported_db_path / exported_csv_dir via get_status (or call export_db / export_csv if not yet exported), then pass that path to the companion Python MCP server. "
                                     "Data scaling note: format characters c/C/e/E are ALREADY divided by 100.0 during decoding (do not divide by 100 again); format 'L' (lat/lon) remains raw int32 (deg*1e7)."));

        _sendJsonRpcResult(socket, id, result, _sessionId);
        return;
    }

    if (method == QLatin1String("ping")) {
        _sendJsonRpcResult(socket, id, QJsonObject(), sid);
        return;
    }

    if (method == QLatin1String("tools/list")) {
        QJsonObject result;
        result.insert(QStringLiteral("tools"), _buildToolsList());
        _sendJsonRpcResult(socket, id, result, sid);
        return;
    }

    if (method == QLatin1String("resources/list")) {
        QJsonObject result;
        result.insert(QStringLiteral("resources"), QJsonArray());
        _sendJsonRpcResult(socket, id, result, sid);
        return;
    }

    if (method == QLatin1String("prompts/list")) {
        QJsonObject result;
        result.insert(QStringLiteral("prompts"), QJsonArray());
        _sendJsonRpcResult(socket, id, result, sid);
        return;
    }

    if (method == QLatin1String("tools/call")) {
        const QString toolName = params.value(QStringLiteral("name")).toString();
        const QJsonObject toolArgs = params.value(QStringLiteral("arguments")).toObject();
        _handleToolCall(socket, id, sid, toolName, toolArgs);
        return;
    }

    _sendJsonRpcError(socket, id, -32601, QStringLiteral("Method not found: ") + method, sid);
}

static QJsonObject makeProp(const QString& type, const QString& desc)
{
    QJsonObject o;
    o.insert(QStringLiteral("type"), type);
    o.insert(QStringLiteral("description"), desc);
    return o;
}

static QJsonObject makeToolDef(const QString& name, const QString& desc,
                               const QJsonObject& properties,
                               const QStringList& required = QStringList())
{
    QJsonObject schema;
    schema.insert(QStringLiteral("type"), QStringLiteral("object"));
    schema.insert(QStringLiteral("properties"), properties);
    if (!required.isEmpty()) {
        QJsonArray reqArr;
        for (const QString& r : required) reqArr.append(r);
        schema.insert(QStringLiteral("required"), reqArr);
    }

    QJsonObject tool;
    tool.insert(QStringLiteral("name"), name);
    tool.insert(QStringLiteral("description"), desc);
    tool.insert(QStringLiteral("inputSchema"), schema);
    return tool;
}

QJsonArray APLMcpServer::_buildToolsList() const
{
    QJsonArray tools;

    // 1. Log & structure tools
    tools.append(makeToolDef(
        QStringLiteral("get_status"),
        QStringLiteral("Get current ArduPilotLog status: loaded log path, mode (bin/csv), time unit, table_split, trim window, table count, plotted curves, and axis ranges."),
        QJsonObject()));

    {
        QJsonObject p;
        p.insert(QStringLiteral("path"), makeProp(QStringLiteral("string"), QStringLiteral("Absolute path to a .bin/.BIN or .csv log file.")));
        p.insert(QStringLiteral("table_split"), makeProp(QStringLiteral("boolean"), QStringLiteral("Optional: enable/disable splitting multi-instance messages (e.g., BARO0/BARO1) before decoding.")));
        tools.append(makeToolDef(QStringLiteral("open_log"),
                                 QStringLiteral("Open and decode an ArduPilot .bin or .csv log file in ArduPilotLog."),
                                 p, {QStringLiteral("path")}));
    }

    {
        QJsonObject p;
        p.insert(QStringLiteral("keyword"), makeProp(QStringLiteral("string"), QStringLiteral("Optional case-insensitive substring filter for table names.")));
        p.insert(QStringLiteral("non_empty_only"), makeProp(QStringLiteral("boolean"), QStringLiteral("Only return tables with at least 1 row (default true).")));
        tools.append(makeToolDef(QStringLiteral("list_tables"),
                                 QStringLiteral("List loaded message tables with sample counts and field counts."),
                                 p));
    }

    {
        QJsonObject p;
        p.insert(QStringLiteral("table"), makeProp(QStringLiteral("string"), QStringLiteral("Exact table name (e.g., ATT, PIDR, BARO0 when Split Table is on).")));
        tools.append(makeToolDef(QStringLiteral("get_table_fields"),
                                 QStringLiteral("List all fields of a message table along with DataFlash format characters and scaling notes (c/C/e/E already divided by 100.0)."),
                                 p, {QStringLiteral("table")}));
    }

    // 2. Direct flight data queries
    {
        QJsonObject p;
        p.insert(QStringLiteral("keyword"), makeProp(QStringLiteral("string"), QStringLiteral("Optional case-insensitive substring filter for parameter names (e.g., ATC_RAT_RLL).")));
        p.insert(QStringLiteral("limit"), makeProp(QStringLiteral("integer"), QStringLiteral("Maximum number of parameters to return (default 200, max 2000).")));
        tools.append(makeToolDef(QStringLiteral("get_params"),
                                 QStringLiteral("Query ArduPilot PARM table values and detect parameters that changed during flight."),
                                 p));
    }

    {
        QJsonObject typesProp = makeProp(QStringLiteral("array"), QStringLiteral("Optional list of event tables to include: MSG, MODE, EV (default all three)."));
        QJsonObject itemObj;
        itemObj.insert(QStringLiteral("type"), QStringLiteral("string"));
        typesProp.insert(QStringLiteral("items"), itemObj);

        QJsonObject p;
        p.insert(QStringLiteral("types"), typesProp);
        p.insert(QStringLiteral("start_sec"), makeProp(QStringLiteral("number"), QStringLiteral("Optional start time in seconds.")));
        p.insert(QStringLiteral("end_sec"), makeProp(QStringLiteral("number"), QStringLiteral("Optional end time in seconds.")));
        p.insert(QStringLiteral("limit"), makeProp(QStringLiteral("integer"), QStringLiteral("Maximum number of events to return (default 200, max 2000).")));
        tools.append(makeToolDef(QStringLiteral("get_events"),
                                 QStringLiteral("Read chronological flight timeline combining MSG alerts/text, MODE changes, and EV events."),
                                 p));
    }

    {
        QJsonObject p;
        p.insert(QStringLiteral("table"), makeProp(QStringLiteral("string"), QStringLiteral("Table name (e.g., ATT).")));
        p.insert(QStringLiteral("field"), makeProp(QStringLiteral("string"), QStringLiteral("Numeric field name (e.g., Roll).")));
        p.insert(QStringLiteral("start_sec"), makeProp(QStringLiteral("number"), QStringLiteral("Optional window start time in seconds.")));
        p.insert(QStringLiteral("end_sec"), makeProp(QStringLiteral("number"), QStringLiteral("Optional window end time in seconds.")));
        p.insert(QStringLiteral("max_points"), makeProp(QStringLiteral("integer"), QStringLiteral("Maximum downsampled [time_sec, value] samples to return (default 200, 0 for stats only, max 2000).")));
        tools.append(makeToolDef(QStringLiteral("query_series"),
                                 QStringLiteral("Compute exact statistics (count, min, max, mean, std, peak timestamps) and downsampled time-series points for a table field."),
                                 p, {QStringLiteral("table"), QStringLiteral("field")}));
    }

    // 3. Plotting & screenshot
    {
        QJsonObject itemProps;
        itemProps.insert(QStringLiteral("table"), makeProp(QStringLiteral("string"), QStringLiteral("Table name.")));
        itemProps.insert(QStringLiteral("field"), makeProp(QStringLiteral("string"), QStringLiteral("Field name.")));
        itemProps.insert(QStringLiteral("scale"), makeProp(QStringLiteral("number"), QStringLiteral("Optional Y scale multiplier (default 1.0).")));
        itemProps.insert(QStringLiteral("offset_x"), makeProp(QStringLiteral("integer"), QStringLiteral("Optional raw time offset X (default 0).")));
        itemProps.insert(QStringLiteral("offset_y"), makeProp(QStringLiteral("number"), QStringLiteral("Optional Y offset before scale (default 0.0).")));
        itemProps.insert(QStringLiteral("line_style"), makeProp(QStringLiteral("integer"), QStringLiteral("Optional LineStyle 0..9 (default 0).")));
        itemProps.insert(QStringLiteral("color"), makeProp(QStringLiteral("integer"), QStringLiteral("Optional Color index 0..9 (omit for auto color).")));

        QJsonObject itemSchema;
        itemSchema.insert(QStringLiteral("type"), QStringLiteral("object"));
        itemSchema.insert(QStringLiteral("properties"), itemProps);
        itemSchema.insert(QStringLiteral("required"), QJsonArray{QStringLiteral("table"), QStringLiteral("field")});

        QJsonObject seriesProp = makeProp(QStringLiteral("array"), QStringLiteral("List of curves to plot on the main QCustomPlot canvas."));
        seriesProp.insert(QStringLiteral("items"), itemSchema);

        QJsonObject p;
        p.insert(QStringLiteral("series"), seriesProp);
        p.insert(QStringLiteral("clear_first"), makeProp(QStringLiteral("boolean"), QStringLiteral("Clear existing curves before plotting (default true).")));
        tools.append(makeToolDef(QStringLiteral("plot_fields"),
                                 QStringLiteral("Plot one or more log fields directly in the ArduPilotLog main window."),
                                 p, {QStringLiteral("series")}));
    }

    {
        QJsonObject p;
        p.insert(QStringLiteral("path"), makeProp(QStringLiteral("string"), QStringLiteral("Absolute path to a .conf plotting script file.")));
        tools.append(makeToolDef(QStringLiteral("load_conf"),
                                 QStringLiteral("Load and render a .conf plotting script (including reference lines) on the main plot."),
                                 p, {QStringLiteral("path")}));
    }

    {
        QJsonObject p;
        p.insert(QStringLiteral("start_sec"), makeProp(QStringLiteral("number"), QStringLiteral("Left X-axis bound in seconds.")));
        p.insert(QStringLiteral("end_sec"), makeProp(QStringLiteral("number"), QStringLiteral("Right X-axis bound in seconds.")));
        p.insert(QStringLiteral("rescale_y"), makeProp(QStringLiteral("boolean"), QStringLiteral("Auto-fit Y axis to visible data (default true).")));
        tools.append(makeToolDef(QStringLiteral("set_time_range"),
                                 QStringLiteral("Zoom/pan the main plot X-axis to a specific time window in seconds."),
                                 p, {QStringLiteral("start_sec"), QStringLiteral("end_sec")}));
    }

    tools.append(makeToolDef(
        QStringLiteral("clear_plot"),
        QStringLiteral("Clear all plotted curves and uncheck all fields in the message tree."),
        QJsonObject()));

    {
        QJsonObject p;
        p.insert(QStringLiteral("width"), makeProp(QStringLiteral("integer"), QStringLiteral("Output PNG width in pixels (default 1280, range 320..3840).")));
        p.insert(QStringLiteral("height"), makeProp(QStringLiteral("integer"), QStringLiteral("Output PNG height in pixels (default 720, range 240..2160).")));
        p.insert(QStringLiteral("save_path"), makeProp(QStringLiteral("string"), QStringLiteral("Optional absolute file path to also save the rendered PNG on disk.")));
        tools.append(makeToolDef(QStringLiteral("capture_plot"),
                                 QStringLiteral("Render the current QCustomPlot canvas to a PNG image and return it directly as an MCP image block for visual inspection."),
                                 p));
    }

    // 4. Trim & Export
    {
        QJsonObject p;
        p.insert(QStringLiteral("start_raw"), makeProp(QStringLiteral("integer"), QStringLiteral("Trim start timestamp in raw TimeUS (or TimeMS). Set both 0 to clear trim.")));
        p.insert(QStringLiteral("end_raw"), makeProp(QStringLiteral("integer"), QStringLiteral("Trim end timestamp in raw TimeUS (or TimeMS). Set both 0 to clear trim.")));
        tools.append(makeToolDef(QStringLiteral("trim_log"),
                                 QStringLiteral("Trim the currently loaded binary log to [start_raw, end_raw] (preserving PARM/FMTU/UNIT/MULT) and re-decode."),
                                 p, {QStringLiteral("start_raw"), QStringLiteral("end_raw")}));
    }

    {
        QJsonObject p;
        p.insert(QStringLiteral("output_path"), makeProp(QStringLiteral("string"), QStringLiteral("Optional output .db path. Omit to use default naming in the log folder.")));
        tools.append(makeToolDef(QStringLiteral("export_db"),
                                 QStringLiteral("Export the currently loaded binary log to a SQLite .db database."),
                                 p));
    }

    tools.append(makeToolDef(
        QStringLiteral("export_csv"),
        QStringLiteral("Export the currently loaded binary log to a <log>_csv/ folder with metadata.json."),
        QJsonObject()));

    return tools;
}

QJsonObject APLMcpServer::_makeTextToolResult(const QJsonObject& payload, bool isError) const
{
    QJsonObject textBlock;
    textBlock.insert(QStringLiteral("type"), QStringLiteral("text"));
    textBlock.insert(QStringLiteral("text"), QString::fromUtf8(QJsonDocument(payload).toJson(QJsonDocument::Indented)));

    QJsonArray content;
    content.append(textBlock);

    QJsonObject res;
    res.insert(QStringLiteral("content"), content);
    res.insert(QStringLiteral("isError"), isError);
    return res;
}

QJsonObject APLMcpServer::_makeErrorToolResult(const QString& message) const
{
    QJsonObject payload;
    payload.insert(QStringLiteral("error"), message);
    return _makeTextToolResult(payload, true);
}

QJsonObject APLMcpServer::_collectStatusObject() const
{
    QJsonObject obj;
    Dialog* dlg = _mainWindow ? _mainWindow->dialog() : nullptr;
    APLDataCache* cache = APLDataCache::get_singleton();

    const QString logPath = dlg ? dlg->get_logdir() : QString();
    const bool csvMode = dlg ? dlg->get_csv_mode() : false;
    const int tableCount = csvMode ? (dlg ? dlg->got_csvFileNames().size() : 0)
                                   : (cache ? cache->getTableNum() : 0);

    obj.insert(QStringLiteral("log_loaded"), !logPath.isEmpty() && tableCount > 0);
    obj.insert(QStringLiteral("log_path"), logPath);
    obj.insert(QStringLiteral("mode"), logPath.isEmpty() ? QStringLiteral("none")
                                                         : (csvMode ? QStringLiteral("csv") : QStringLiteral("bin")));
    obj.insert(QStringLiteral("x_unit"), (_mainWindow && _mainWindow->x_unit == 1) ? QStringLiteral("TimeMS") : QStringLiteral("TimeUS"));
    obj.insert(QStringLiteral("table_split"), dlg ? dlg->get_table_split() : false);
    obj.insert(QStringLiteral("trim_from"), static_cast<qint64>(dlg ? dlg->get_trim_from() : 0));
    obj.insert(QStringLiteral("trim_to"), static_cast<qint64>(dlg ? dlg->get_trim_to() : 0));
    obj.insert(QStringLiteral("table_count"), tableCount);
    obj.insert(QStringLiteral("mcp_port"), _port);
    obj.insert(QStringLiteral("window_visible"), _mainWindow ? _mainWindow->isVisible() : false);

    QString exportedDbPath;
    if (!csvMode && dlg && !logPath.isEmpty()) {
        const QString dbName = dlg->get_db_name();
        if (!dbName.isEmpty() && QFileInfo::exists(dbName)) {
            exportedDbPath = QFileInfo(dbName).absoluteFilePath();
        } else {
            const QString defaultDb = dlg->defaultDbExportPath();
            if (!defaultDb.isEmpty() && QFileInfo::exists(defaultDb)) {
                exportedDbPath = QFileInfo(defaultDb).absoluteFilePath();
            }
        }
    }

    QString exportedCsvDir;
    if (!logPath.isEmpty()) {
        if (csvMode) {
            const QString csvDir = QFileInfo(logPath).absolutePath();
            if (QDir(csvDir).exists()) {
                exportedCsvDir = QDir(csvDir).absolutePath();
            }
        } else {
            const QString cacheExportDir = cache ? cache->get_export_dir() : QString();
            if (!cacheExportDir.isEmpty() && QDir(cacheExportDir).exists()) {
                exportedCsvDir = QDir(cacheExportDir).absolutePath();
            } else {
                const QFileInfo logFi(logPath);
                const QString defaultCsvDir = logFi.absolutePath() + QLatin1Char('/') + logFi.completeBaseName() + QStringLiteral("_csv");
                const QDir defaultDir(defaultCsvDir);
                if (defaultDir.exists() && QFile::exists(defaultDir.filePath(QStringLiteral("metadata.json")))) {
                    exportedCsvDir = defaultDir.absolutePath();
                }
            }
        }
    }

    obj.insert(QStringLiteral("exported_db_path"), exportedDbPath);
    obj.insert(QStringLiteral("exported_csv_dir"), exportedCsvDir);

    QJsonArray curves;
    if (_mainWindow) {
        QCustomPlot* cp = _mainWindow->ui().customPlot;
        for (int i = 0; i < cp->graphCount(); ++i) {
            if (cp->graph(i)) {
                curves.append(cp->graph(i)->name());
            }
        }
        QCPRange xr = cp->xAxis->range();
        QCPRange yr = cp->yAxis->range();
        obj.insert(QStringLiteral("x_range_sec"), QJsonArray{xr.lower, xr.upper});
        obj.insert(QStringLiteral("y_range"), QJsonArray{yr.lower, yr.upper});
    }
    obj.insert(QStringLiteral("plotted_curves"), curves);
    return obj;
}

void APLMcpServer::_handleToolCall(QTcpSocket* socket, const QJsonValue& id, const QString& sessionId,
                                   const QString& toolName, const QJsonObject& args)
{
    if (toolName == QLatin1String("open_log")) {
        _toolOpenLogAsync(socket, id, sessionId, args);
        return;
    }
    if (toolName == QLatin1String("trim_log")) {
        _toolTrimLogAsync(socket, id, sessionId, args);
        return;
    }
    if (toolName == QLatin1String("export_db")) {
        _toolExportDbAsync(socket, id, sessionId, args);
        return;
    }
    if (toolName == QLatin1String("export_csv")) {
        _toolExportCsvAsync(socket, id, sessionId);
        return;
    }

    QJsonObject result;
    if (toolName == QLatin1String("get_status")) {
        result = _toolGetStatus();
    } else if (toolName == QLatin1String("list_tables")) {
        result = _toolListTables(args);
    } else if (toolName == QLatin1String("get_table_fields")) {
        result = _toolGetTableFields(args);
    } else if (toolName == QLatin1String("get_params")) {
        result = _toolGetParams(args);
    } else if (toolName == QLatin1String("get_events")) {
        result = _toolGetEvents(args);
    } else if (toolName == QLatin1String("query_series")) {
        result = _toolQuerySeries(args);
    } else if (toolName == QLatin1String("plot_fields")) {
        result = _toolPlotFields(args);
    } else if (toolName == QLatin1String("load_conf")) {
        result = _toolLoadConf(args);
    } else if (toolName == QLatin1String("set_time_range")) {
        result = _toolSetTimeRange(args);
    } else if (toolName == QLatin1String("clear_plot")) {
        result = _toolClearPlot();
    } else if (toolName == QLatin1String("capture_plot")) {
        result = _toolCapturePlot(args);
    } else {
        _sendJsonRpcError(socket, id, -32602, QStringLiteral("Unknown tool: ") + toolName, sessionId);
        return;
    }

    _sendJsonRpcResult(socket, id, result, sessionId);
}

QJsonObject APLMcpServer::_toolGetStatus()
{
    return _makeTextToolResult(_collectStatusObject());
}

QJsonObject APLMcpServer::_toolListTables(const QJsonObject& args)
{
    const QString keyword = args.value(QStringLiteral("keyword")).toString().trimmed();
    const bool nonEmptyOnly = args.value(QStringLiteral("non_empty_only")).toBool(true);
    Dialog* dlg = _mainWindow->dialog();
    APLDataCache* cache = APLDataCache::get_singleton();

    QJsonArray arr;
    if (dlg->get_csv_mode()) {
        for (const QString& fn : dlg->got_csvFileNames()) {
            const QString table = QFileInfo(fn).completeBaseName();
            if (!keyword.isEmpty() && !table.contains(keyword, Qt::CaseInsensitive)) continue;
            QJsonObject item;
            item.insert(QStringLiteral("table"), table);
            item.insert(QStringLiteral("base_name"), QString());
            item.insert(QStringLiteral("fields"), dlg->got_csvFieldNames(fn).size());
            arr.append(item);
        }
    } else {
        const int count = cache->getTableNum();
        for (int i = 0; i < count; ++i) {
            const QString table = cache->getTableName(i);
            const int rows = cache->getRowCount(table);
            if (nonEmptyOnly && rows <= 0) continue;
            if (!keyword.isEmpty() && !table.contains(keyword, Qt::CaseInsensitive)) continue;
            QJsonObject item;
            item.insert(QStringLiteral("table"), table);
            item.insert(QStringLiteral("base_name"), cache->splitBaseName(table));
            item.insert(QStringLiteral("rows"), rows);
            item.insert(QStringLiteral("fields"), cache->getItemCount(table));
            arr.append(item);
        }
    }

    QJsonObject out;
    out.insert(QStringLiteral("count"), arr.size());
    out.insert(QStringLiteral("tables"), arr);
    return _makeTextToolResult(out);
}

static void describeFormatChar(char c, QString& typeOut, QString& scalingOut, QString& noteOut)
{
    scalingOut = QStringLiteral("raw");
    noteOut.clear();
    switch (c) {
    case 'c': typeOut = QStringLiteral("int16->double");  scalingOut = QStringLiteral("/100.0 (already applied)"); noteOut = QStringLiteral("Do NOT divide by 100 again"); break;
    case 'C': typeOut = QStringLiteral("uint16->double"); scalingOut = QStringLiteral("/100.0 (already applied)"); noteOut = QStringLiteral("Do NOT divide by 100 again"); break;
    case 'e': typeOut = QStringLiteral("int32->double");  scalingOut = QStringLiteral("/100.0 (already applied)"); noteOut = QStringLiteral("Do NOT divide by 100 again"); break;
    case 'E': typeOut = QStringLiteral("uint32->double"); scalingOut = QStringLiteral("/100.0 (already applied)"); noteOut = QStringLiteral("Do NOT divide by 100 again"); break;
    case 'L': typeOut = QStringLiteral("int32");          scalingOut = QStringLiteral("raw (deg*1e7, NOT scaled)"); noteOut = QStringLiteral("Divide by 1e7 for degrees"); break;
    case 'a': typeOut = QStringLiteral("int16[32]");      noteOut = QStringLiteral("Expanded into 32 columns (<label>0..31) in DB/CSV"); break;
    case 'b': typeOut = QStringLiteral("int8"); break;
    case 'B': typeOut = QStringLiteral("uint8"); break;
    case 'M': typeOut = QStringLiteral("uint8 (flight mode)"); break;
    case 'h': typeOut = QStringLiteral("int16"); break;
    case 'H': typeOut = QStringLiteral("uint16"); break;
    case 'i': typeOut = QStringLiteral("int32"); break;
    case 'I': typeOut = QStringLiteral("uint32"); break;
    case 'q': typeOut = QStringLiteral("int64"); break;
    case 'Q': typeOut = QStringLiteral("uint64"); break;
    case 'f': typeOut = QStringLiteral("float"); break;
    case 'd': typeOut = QStringLiteral("double"); break;
    case 'n': typeOut = QStringLiteral("char[4]"); break;
    case 'N': typeOut = QStringLiteral("char[16]"); break;
    case 'Z': typeOut = QStringLiteral("char[64]"); break;
    default:  typeOut = QStringLiteral("unknown"); break;
    }
}

QJsonObject APLMcpServer::_toolGetTableFields(const QJsonObject& args)
{
    const QString table = args.value(QStringLiteral("table")).toString().trimmed();
    if (table.isEmpty()) {
        return _makeErrorToolResult(QStringLiteral("Missing required argument: table"));
    }

    Dialog* dlg = _mainWindow->dialog();
    APLDataCache* cache = APLDataCache::get_singleton();
    const QStringList headers = _mainWindow->getFieldList(table);
    if (headers.isEmpty()) {
        return _makeErrorToolResult(QStringLiteral("Table not found: ") + table);
    }

    const QString fmt = dlg->get_csv_mode() ? QString() : cache->getTableFormat(table);
    QJsonArray fieldsArr;
    for (int i = 0; i < headers.size(); ++i) {
        QJsonObject f;
        f.insert(QStringLiteral("name"), headers[i]);
        if (i < fmt.size()) {
            const char c = fmt[i].toLatin1();
            QString t, sc, note;
            describeFormatChar(c, t, sc, note);
            f.insert(QStringLiteral("format_char"), QString(QChar::fromLatin1(c)));
            f.insert(QStringLiteral("type"), t);
            f.insert(QStringLiteral("scaling"), sc);
            if (!note.isEmpty()) f.insert(QStringLiteral("note"), note);
        }
        fieldsArr.append(f);
    }

    QJsonObject out;
    out.insert(QStringLiteral("table"), table);
    out.insert(QStringLiteral("base_name"), dlg->get_csv_mode() ? QString() : cache->splitBaseName(table));
    out.insert(QStringLiteral("rows"), dlg->get_csv_mode() ? -1 : cache->getRowCount(table));
    out.insert(QStringLiteral("format"), fmt);
    out.insert(QStringLiteral("fields"), fieldsArr);
    return _makeTextToolResult(out);
}

QJsonObject APLMcpServer::_toolGetParams(const QJsonObject& args)
{
    APLDataCache* cache = APLDataCache::get_singleton();
    if (_mainWindow->dialog()->get_csv_mode()) {
        return _makeErrorToolResult(QStringLiteral("get_params requires a binary log (.bin) loaded in memory."));
    }

    const QStringList headers = cache->getTableHeaders(QStringLiteral("PARM"));
    if (headers.isEmpty()) {
        return _makeErrorToolResult(QStringLiteral("PARM table not found in the loaded log."));
    }

    const int nameIdx = headers.indexOf(QStringLiteral("Name"));
    const int valIdx  = headers.indexOf(QStringLiteral("Value"));
    const int defIdx  = headers.indexOf(QStringLiteral("Default"));
    const int timeIdx = 0;
    if (nameIdx < 0 || valIdx < 0) {
        return _makeErrorToolResult(QStringLiteral("PARM table missing Name/Value columns."));
    }

    const QString keyword = args.value(QStringLiteral("keyword")).toString().trimmed();
    const int limit = qBound(1, args.value(QStringLiteral("limit")).toInt(200), 2000);
    const double timeDiv = (_mainWindow->x_unit == 1) ? 1000.0 : 1000000.0;

    struct ParamRecord {
        QString name;
        double value = 0.0;
        bool hasDefault = false;
        double defaultVal = 0.0;
        QJsonArray history;
        bool changed = false;
    };

    QMap<QString, ParamRecord> paramMap;
    const QList<QVector<QVariant>> rows = cache->getParsedRows(QStringLiteral("PARM"));
    for (const QVector<QVariant>& r : rows) {
        if (r.size() <= qMax(nameIdx, valIdx)) continue;
        const QString name = r[nameIdx].toString().trimmed();
        if (name.isEmpty()) continue;
        const double val = r[valIdx].toDouble();
        const double tSec = (r.size() > timeIdx) ? (r[timeIdx].toDouble() / timeDiv) : 0.0;

        auto it = paramMap.find(name);
        if (it == paramMap.end()) {
            ParamRecord rec;
            rec.name = name;
            rec.value = val;
            if (defIdx >= 0 && r.size() > defIdx) {
                rec.hasDefault = true;
                rec.defaultVal = r[defIdx].toDouble();
            }
            QJsonObject h;
            h.insert(QStringLiteral("time_sec"), tSec);
            h.insert(QStringLiteral("value"), val);
            rec.history.append(h);
            paramMap.insert(name, rec);
        } else {
            if (!qFuzzyCompare(it->value + 1.0, val + 1.0)) {
                it->changed = true;
                it->value = val;
                QJsonObject h;
                h.insert(QStringLiteral("time_sec"), tSec);
                h.insert(QStringLiteral("value"), val);
                it->history.append(h);
            }
        }
    }

    int matched = 0;
    int changedCount = 0;
    QJsonArray outParams;
    for (auto it = paramMap.constBegin(); it != paramMap.constEnd(); ++it) {
        if (it->changed) ++changedCount;
        if (!keyword.isEmpty() && !it->name.contains(keyword, Qt::CaseInsensitive)) continue;
        ++matched;
        if (outParams.size() < limit) {
            QJsonObject p;
            p.insert(QStringLiteral("name"), it->name);
            p.insert(QStringLiteral("value"), it->value);
            if (it->hasDefault) p.insert(QStringLiteral("default"), it->defaultVal);
            if (it->changed) {
                p.insert(QStringLiteral("changed_in_flight"), true);
                p.insert(QStringLiteral("history"), it->history);
            }
            outParams.append(p);
        }
    }

    QJsonObject out;
    out.insert(QStringLiteral("total_unique"), paramMap.size());
    out.insert(QStringLiteral("changed_in_flight_count"), changedCount);
    out.insert(QStringLiteral("matched"), matched);
    out.insert(QStringLiteral("returned"), outParams.size());
    out.insert(QStringLiteral("params"), outParams);
    return _makeTextToolResult(out);
}

QJsonObject APLMcpServer::_toolGetEvents(const QJsonObject& args)
{
    APLDataCache* cache = APLDataCache::get_singleton();
    if (_mainWindow->dialog()->get_csv_mode()) {
        return _makeErrorToolResult(QStringLiteral("get_events requires a binary log (.bin) loaded in memory."));
    }

    QStringList wantedTypes;
    if (args.contains(QStringLiteral("types")) && args.value(QStringLiteral("types")).isArray()) {
        for (const QJsonValue& v : args.value(QStringLiteral("types")).toArray()) {
            const QString s = v.toString().trimmed().toUpper();
            if (!s.isEmpty()) wantedTypes << s;
        }
    }
    if (wantedTypes.isEmpty()) {
        wantedTypes << QStringLiteral("MSG") << QStringLiteral("MODE") << QStringLiteral("EV");
    }

    const bool hasStart = args.contains(QStringLiteral("start_sec")) && args.value(QStringLiteral("start_sec")).isDouble();
    const bool hasEnd   = args.contains(QStringLiteral("end_sec")) && args.value(QStringLiteral("end_sec")).isDouble();
    const double startSec = hasStart ? args.value(QStringLiteral("start_sec")).toDouble() : -1e18;
    const double endSec   = hasEnd   ? args.value(QStringLiteral("end_sec")).toDouble()   :  1e18;
    const int limit = qBound(1, args.value(QStringLiteral("limit")).toInt(200), 2000);
    const double timeDiv = (_mainWindow->x_unit == 1) ? 1000.0 : 1000000.0;

    struct EventItem {
        double timeSec;
        QJsonObject obj;
    };
    QVector<EventItem> items;

    for (const QString& typeName : wantedTypes) {
        const QStringList headers = cache->getTableHeaders(typeName);
        if (headers.isEmpty()) continue;
        const QList<QVector<QVariant>> rows = cache->getParsedRows(typeName);
        for (const QVector<QVariant>& r : rows) {
            if (r.isEmpty()) continue;
            const double tSec = r[0].toDouble() / timeDiv;
            if (tSec < startSec || tSec > endSec) continue;

            QJsonObject ev;
            ev.insert(QStringLiteral("type"), typeName);
            ev.insert(QStringLiteral("time_sec"), tSec);
            for (int c = 1; c < headers.size() && c < r.size(); ++c) {
                ev.insert(headers[c], QJsonValue::fromVariant(r[c]));
            }
            items.append({tSec, ev});
        }
    }

    std::stable_sort(items.begin(), items.end(), [](const EventItem& a, const EventItem& b) {
        return a.timeSec < b.timeSec;
    });

    QJsonArray eventsArr;
    const int toTake = qMin(items.size(), limit);
    for (int i = 0; i < toTake; ++i) {
        eventsArr.append(items[i].obj);
    }

    QJsonObject out;
    out.insert(QStringLiteral("total_matched"), items.size());
    out.insert(QStringLiteral("returned"), eventsArr.size());
    out.insert(QStringLiteral("events"), eventsArr);
    return _makeTextToolResult(out);
}

QJsonObject APLMcpServer::_toolQuerySeries(const QJsonObject& args)
{
    const QString table = args.value(QStringLiteral("table")).toString().trimmed();
    const QString field = args.value(QStringLiteral("field")).toString().trimmed();
    if (table.isEmpty() || field.isEmpty()) {
        return _makeErrorToolResult(QStringLiteral("Missing required arguments: table and field."));
    }

    const bool hasStart = args.contains(QStringLiteral("start_sec")) && args.value(QStringLiteral("start_sec")).isDouble();
    const bool hasEnd   = args.contains(QStringLiteral("end_sec")) && args.value(QStringLiteral("end_sec")).isDouble();
    const double startSec = hasStart ? args.value(QStringLiteral("start_sec")).toDouble() : -1e18;
    const double endSec   = hasEnd   ? args.value(QStringLiteral("end_sec")).toDouble()   :  1e18;
    const int maxPoints = qBound(0, args.value(QStringLiteral("max_points")).toInt(200), 2000);
    const double timeDiv = (_mainWindow->x_unit == 1) ? 1000.0 : 1000000.0;

    QVector<double> tRaw, yRaw;
    Dialog* dlg = _mainWindow->dialog();
    if (dlg->get_csv_mode()) {
        QString csvFile;
        for (const QString& fn : dlg->got_csvFileNames()) {
            if (QFileInfo(fn).completeBaseName() == table) {
                csvFile = fn;
                break;
            }
        }
        if (csvFile.isEmpty()) {
            return _makeErrorToolResult(QStringLiteral("CSV table not found: ") + table);
        }
        const QStringList hdrs = dlg->got_csvFieldNames(csvFile);
        if (hdrs.isEmpty() || !hdrs.contains(field)) {
            return _makeErrorToolResult(QStringLiteral("Field not found in CSV table: ") + table + "." + field);
        }
        const QString xField = hdrs.first();
        QStringList req = {xField};
        if (field != xField) req << field;
        const QMap<QString, QStringList> cols = dlg->got_csvMultipleFieldData(csvFile, req);
        const QStringList xStr = cols.value(xField);
        const QStringList yStr = cols.value(field);
        const int n = qMin(xStr.size(), yStr.size());
        tRaw.reserve(n);
        yRaw.reserve(n);
        for (int i = 0; i < n; ++i) {
            tRaw.append(xStr[i].toDouble());
            yRaw.append(yStr[i].toDouble());
        }
    } else {
        APLDataCache* cache = APLDataCache::get_singleton();
        const int n = cache->getRowCount(table);
        if (n <= 0) {
            return _makeErrorToolResult(QStringLiteral("Table not found or empty: ") + table);
        }
        const QString timeField = (_mainWindow->x_unit == 1) ? QStringLiteral("TimeMS") : QStringLiteral("TimeUS");
        if (!cache->getData(table, timeField, n, tRaw) || !cache->getData(table, field, n, yRaw)) {
            return _makeErrorToolResult(QStringLiteral("Failed to read field: ") + table + "." + field);
        }
    }

    QVector<double> tWin, yWin;
    tWin.reserve(tRaw.size());
    yWin.reserve(yRaw.size());

    double minV = 1e300, maxV = -1e300;
    double minT = 0.0, maxT = 0.0;
    double sum = 0.0;

    for (int i = 0; i < tRaw.size(); ++i) {
        const double ts = tRaw[i] / timeDiv;
        if (ts < startSec || ts > endSec) continue;
        const double v = yRaw[i];
        if (!std::isfinite(v)) continue;
        tWin.append(ts);
        yWin.append(v);
        sum += v;
        if (v < minV) { minV = v; minT = ts; }
        if (v > maxV) { maxV = v; maxT = ts; }
    }

    if (tWin.isEmpty()) {
        return _makeErrorToolResult(QStringLiteral("No samples found in the requested time window."));
    }

    const int count = tWin.size();
    const double mean = sum / count;
    double varSum = 0.0;
    for (int i = 0; i < count; ++i) {
        const double d = yWin[i] - mean;
        varSum += d * d;
    }
    const double stdDev = std::sqrt(varSum / count);

    QJsonArray samples;
    if (maxPoints > 0) {
        if (count <= maxPoints) {
            for (int i = 0; i < count; ++i) {
                samples.append(QJsonArray{tWin[i], yWin[i]});
            }
        } else {
            for (int k = 0; k < maxPoints; ++k) {
                const int idx = (maxPoints == 1)
                                    ? 0
                                    : static_cast<int>(std::llround(static_cast<double>(k) * (count - 1) / (maxPoints - 1)));
                samples.append(QJsonArray{tWin[idx], yWin[idx]});
            }
        }
    }

    QJsonObject stats;
    stats.insert(QStringLiteral("count"), count);
    stats.insert(QStringLiteral("first_time_sec"), tWin.first());
    stats.insert(QStringLiteral("last_time_sec"), tWin.last());
    stats.insert(QStringLiteral("first_value"), yWin.first());
    stats.insert(QStringLiteral("last_value"), yWin.last());
    stats.insert(QStringLiteral("min"), minV);
    stats.insert(QStringLiteral("min_time_sec"), minT);
    stats.insert(QStringLiteral("max"), maxV);
    stats.insert(QStringLiteral("max_time_sec"), maxT);
    stats.insert(QStringLiteral("mean"), mean);
    stats.insert(QStringLiteral("std"), stdDev);

    QJsonObject out;
    out.insert(QStringLiteral("table"), table);
    out.insert(QStringLiteral("field"), field);
    out.insert(QStringLiteral("stats"), stats);
    out.insert(QStringLiteral("returned_points"), samples.size());
    out.insert(QStringLiteral("samples"), samples);
    return _makeTextToolResult(out);
}

QJsonObject APLMcpServer::_toolPlotFields(const QJsonObject& args)
{
    const QJsonArray series = args.value(QStringLiteral("series")).toArray();
    if (series.isEmpty()) {
        return _makeErrorToolResult(QStringLiteral("series must be a non-empty array of {table, field}."));
    }

    const bool clearFirst = args.value(QStringLiteral("clear_first")).toBool(true);
    if (clearFirst) {
        _mainWindow->clearGraph();
    }

    QJsonArray plotted;
    QJsonArray skipped;
    for (const QJsonValue& itemVal : series) {
        const QJsonObject item = itemVal.toObject();
        const QString table = item.value(QStringLiteral("table")).toString().trimmed();
        const QString field = item.value(QStringLiteral("field")).toString().trimmed();
        const double scale = item.value(QStringLiteral("scale")).toDouble(1.0);
        const int offsetX = item.value(QStringLiteral("offset_x")).toInt(0);
        const double offsetY = item.value(QStringLiteral("offset_y")).toDouble(0.0);
        const int lineStyle = item.value(QStringLiteral("line_style")).toInt(0);
        const int colorIdx = item.contains(QStringLiteral("color")) ? item.value(QStringLiteral("color")).toInt(-1) : -1;

        if (_mainWindow->plotSeriesFromMcp(table, field, offsetX, offsetY, scale, lineStyle, colorIdx)) {
            plotted.append(QString("%1.%2").arg(table, field));
        } else {
            skipped.append(QString("%1.%2").arg(table, field));
        }
    }

    _mainWindow->ui().customPlot->replot();

    QJsonObject out = _collectStatusObject();
    out.insert(QStringLiteral("plotted"), plotted);
    if (!skipped.isEmpty()) {
        out.insert(QStringLiteral("skipped"), skipped);
    }
    return _makeTextToolResult(out, plotted.isEmpty());
}

QJsonObject APLMcpServer::_toolLoadConf(const QJsonObject& args)
{
    const QString path = args.value(QStringLiteral("path")).toString().trimmed();
    QString err;
    if (!_mainWindow->loadConfFile(path, &err)) {
        return _makeErrorToolResult(err);
    }
    QJsonObject out = _collectStatusObject();
    out.insert(QStringLiteral("conf_path"), path);
    return _makeTextToolResult(out);
}

QJsonObject APLMcpServer::_toolSetTimeRange(const QJsonObject& args)
{
    if (!args.contains(QStringLiteral("start_sec")) || !args.contains(QStringLiteral("end_sec"))) {
        return _makeErrorToolResult(QStringLiteral("Missing start_sec or end_sec."));
    }
    const double startSec = args.value(QStringLiteral("start_sec")).toDouble();
    const double endSec   = args.value(QStringLiteral("end_sec")).toDouble();
    const bool rescaleY   = args.value(QStringLiteral("rescale_y")).toBool(true);
    if (startSec >= endSec) {
        return _makeErrorToolResult(QStringLiteral("start_sec must be less than end_sec."));
    }

    _mainWindow->setViewTimeRange(startSec, endSec, rescaleY);
    return _makeTextToolResult(_collectStatusObject());
}

QJsonObject APLMcpServer::_toolClearPlot()
{
    _mainWindow->clearGraph();
    QJsonObject out = _collectStatusObject();
    out.insert(QStringLiteral("cleared"), true);
    return _makeTextToolResult(out);
}

QJsonObject APLMcpServer::_toolCapturePlot(const QJsonObject& args)
{
    const int width  = qBound(320, args.value(QStringLiteral("width")).toInt(1280), 3840);
    const int height = qBound(240, args.value(QStringLiteral("height")).toInt(720), 2160);
    const QString savePath = args.value(QStringLiteral("save_path")).toString().trimmed();

    const QByteArray pngBytes = _mainWindow->capturePlotPng(width, height);
    if (pngBytes.isEmpty()) {
        return _makeErrorToolResult(QStringLiteral("Failed to render QCustomPlot canvas to PNG."));
    }

    QString savedPath;
    if (!savePath.isEmpty()) {
        QFileInfo fi(savePath);
        QDir().mkpath(fi.absolutePath());
        QFile f(savePath);
        if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            return _makeErrorToolResult(QStringLiteral("Failed to write PNG file: ") + savePath);
        }
        f.write(pngBytes);
        f.close();
        savedPath = fi.absoluteFilePath();
    }

    QJsonObject meta = _collectStatusObject();
    meta.insert(QStringLiteral("width"), width);
    meta.insert(QStringLiteral("height"), height);
    meta.insert(QStringLiteral("png_bytes"), pngBytes.size());
    if (!savedPath.isEmpty()) {
        meta.insert(QStringLiteral("saved_path"), savedPath);
    }

    QJsonObject textBlock;
    textBlock.insert(QStringLiteral("type"), QStringLiteral("text"));
    textBlock.insert(QStringLiteral("text"), QString::fromUtf8(QJsonDocument(meta).toJson(QJsonDocument::Indented)));

    QJsonObject imageBlock;
    imageBlock.insert(QStringLiteral("type"), QStringLiteral("image"));
    imageBlock.insert(QStringLiteral("data"), QString::fromLatin1(pngBytes.toBase64()));
    imageBlock.insert(QStringLiteral("mimeType"), QStringLiteral("image/png"));

    QJsonArray content;
    content.append(textBlock);
    content.append(imageBlock);

    QJsonObject res;
    res.insert(QStringLiteral("content"), content);
    res.insert(QStringLiteral("isError"), false);
    return res;
}

void APLMcpServer::_toolOpenLogAsync(QTcpSocket* socket, const QJsonValue& id,
                                     const QString& sessionId, const QJsonObject& args)
{
    if (_asyncBusy) {
        _sendJsonRpcResult(socket, id, _makeErrorToolResult(QStringLiteral("Another async operation is currently running.")), sessionId);
        return;
    }

    const QString path = args.value(QStringLiteral("path")).toString().trimmed();
    Dialog* dlg = _mainWindow->dialog();

    // 若调用方显式指定 table_split，则在打开前先写好配置避免二次重解码
    if (args.contains(QStringLiteral("table_split")) && args.value(QStringLiteral("table_split")).isBool()) {
        const bool wantSplit = args.value(QStringLiteral("table_split")).toBool();
        if (wantSplit != dlg->get_table_split()) {
            _mainWindow->setSplitCheckedWithoutReopen(wantSplit);
        }
    }

    const QFileInfo fi(path);
    const bool isCsv = (fi.suffix().compare(QStringLiteral("csv"), Qt::CaseInsensitive) == 0);

    if (isCsv) {
        QString err;
        if (!dlg->openLogFile(path, &err)) {
            _sendJsonRpcResult(socket, id, _makeErrorToolResult(err), sessionId);
            return;
        }
        _sendJsonRpcResult(socket, id, _makeTextToolResult(_collectStatusObject()), sessionId);
        return;
    }

    _asyncBusy = true;
    QPointer<QTcpSocket> sockPtr(socket);
    auto doneFlag = QSharedPointer<bool>::create(false);
    auto conn = QSharedPointer<QMetaObject::Connection>::create();

    QTimer* timeoutTimer = new QTimer(this);
    timeoutTimer->setSingleShot(true);

    auto finish = [this, sockPtr, id, sessionId, doneFlag, conn, timeoutTimer](bool timedOut) {
        if (*doneFlag) return;
        *doneFlag = true;
        QObject::disconnect(*conn);
        timeoutTimer->stop();
        timeoutTimer->deleteLater();
        _asyncBusy = false;
        if (timedOut) {
            _sendJsonRpcResult(sockPtr, id, _makeErrorToolResult(QStringLiteral("open_log timed out.")), sessionId);
        } else {
            _sendJsonRpcResult(sockPtr, id, _makeTextToolResult(_collectStatusObject()), sessionId);
        }
    };

    *conn = connect(dlg->getAPLRead(), &APLRead::fileOpened, this, [this, finish]() {
        // 延迟一个事件轮次确保 MainWindow::_fileOpenedTrigger 完成建树与 x_unit 检测
        QTimer::singleShot(0, this, [finish]() { finish(false); });
    });
    connect(timeoutTimer, &QTimer::timeout, this, [finish]() { finish(true); });
    timeoutTimer->start(kAsyncTimeoutMs);

    QString err;
    if (!dlg->openLogFile(path, &err)) {
        *doneFlag = true;
        QObject::disconnect(*conn);
        timeoutTimer->stop();
        timeoutTimer->deleteLater();
        _asyncBusy = false;
        _sendJsonRpcResult(socket, id, _makeErrorToolResult(err), sessionId);
    }
}

void APLMcpServer::_toolTrimLogAsync(QTcpSocket* socket, const QJsonValue& id,
                                     const QString& sessionId, const QJsonObject& args)
{
    if (_asyncBusy) {
        _sendJsonRpcResult(socket, id, _makeErrorToolResult(QStringLiteral("Another async operation is currently running.")), sessionId);
        return;
    }

    const quint64 startRaw = static_cast<quint64>(qMax<qint64>(0, args.value(QStringLiteral("start_raw")).toInteger(0)));
    const quint64 endRaw   = static_cast<quint64>(qMax<qint64>(0, args.value(QStringLiteral("end_raw")).toInteger(0)));

    Dialog* dlg = _mainWindow->dialog();
    _asyncBusy = true;
    QPointer<QTcpSocket> sockPtr(socket);
    auto doneFlag = QSharedPointer<bool>::create(false);
    auto conn = QSharedPointer<QMetaObject::Connection>::create();

    QTimer* timeoutTimer = new QTimer(this);
    timeoutTimer->setSingleShot(true);

    auto finish = [this, sockPtr, id, sessionId, doneFlag, conn, timeoutTimer](bool timedOut) {
        if (*doneFlag) return;
        *doneFlag = true;
        QObject::disconnect(*conn);
        timeoutTimer->stop();
        timeoutTimer->deleteLater();
        _asyncBusy = false;
        if (timedOut) {
            _sendJsonRpcResult(sockPtr, id, _makeErrorToolResult(QStringLiteral("trim_log timed out.")), sessionId);
        } else {
            _sendJsonRpcResult(sockPtr, id, _makeTextToolResult(_collectStatusObject()), sessionId);
        }
    };

    *conn = connect(dlg->getAPLRead(), &APLRead::fileOpened, this, [this, finish]() {
        QTimer::singleShot(0, this, [finish]() { finish(false); });
    });
    connect(timeoutTimer, &QTimer::timeout, this, [finish]() { finish(true); });
    timeoutTimer->start(kAsyncTimeoutMs);

    QString err;
    if (!dlg->trimRange(startRaw, endRaw, &err)) {
        *doneFlag = true;
        QObject::disconnect(*conn);
        timeoutTimer->stop();
        timeoutTimer->deleteLater();
        _asyncBusy = false;
        _sendJsonRpcResult(socket, id, _makeErrorToolResult(err), sessionId);
    }
}

void APLMcpServer::_toolExportDbAsync(QTcpSocket* socket, const QJsonValue& id,
                                      const QString& sessionId, const QJsonObject& args)
{
    if (_asyncBusy) {
        _sendJsonRpcResult(socket, id, _makeErrorToolResult(QStringLiteral("Another async operation is currently running.")), sessionId);
        return;
    }

    Dialog* dlg = _mainWindow->dialog();
    const QString requestedPath = args.value(QStringLiteral("output_path")).toString().trimmed();
    const QString targetPath = requestedPath.isEmpty() ? dlg->defaultDbExportPath() : requestedPath;

    _asyncBusy = true;
    _mainWindow->setSuppressSavePopup(true);
    QPointer<QTcpSocket> sockPtr(socket);
    auto doneFlag = QSharedPointer<bool>::create(false);
    auto conn = QSharedPointer<QMetaObject::Connection>::create();

    QTimer* timeoutTimer = new QTimer(this);
    timeoutTimer->setSingleShot(true);

    auto finish = [this, sockPtr, id, sessionId, targetPath, doneFlag, conn, timeoutTimer](bool timedOut) {
        if (*doneFlag) return;
        *doneFlag = true;
        QObject::disconnect(*conn);
        timeoutTimer->stop();
        timeoutTimer->deleteLater();
        _mainWindow->setSuppressSavePopup(false);
        _asyncBusy = false;

        if (timedOut) {
            _sendJsonRpcResult(sockPtr, id, _makeErrorToolResult(QStringLiteral("export_db timed out.")), sessionId);
            return;
        }
        QFileInfo fi(targetPath);
        QJsonObject out;
        out.insert(QStringLiteral("path"), fi.absoluteFilePath());
        out.insert(QStringLiteral("exists"), fi.exists());
        out.insert(QStringLiteral("size_bytes"), fi.size());
        out.insert(QStringLiteral("tables"), APLDataCache::get_singleton()->getTableNum());
        _sendJsonRpcResult(sockPtr, id, _makeTextToolResult(out, !fi.exists()), sessionId);
    };

    *conn = connect(dlg, &Dialog::saveSuccess, this, [finish]() { finish(false); });
    connect(timeoutTimer, &QTimer::timeout, this, [finish]() { finish(true); });
    timeoutTimer->start(kAsyncTimeoutMs);

    QString err;
    if (!dlg->exportDbToPath(targetPath, &err)) {
        *doneFlag = true;
        QObject::disconnect(*conn);
        timeoutTimer->stop();
        timeoutTimer->deleteLater();
        _mainWindow->setSuppressSavePopup(false);
        _asyncBusy = false;
        _sendJsonRpcResult(socket, id, _makeErrorToolResult(err), sessionId);
    }
}

void APLMcpServer::_toolExportCsvAsync(QTcpSocket* socket, const QJsonValue& id, const QString& sessionId)
{
    if (_asyncBusy) {
        _sendJsonRpcResult(socket, id, _makeErrorToolResult(QStringLiteral("Another async operation is currently running.")), sessionId);
        return;
    }

    Dialog* dlg = _mainWindow->dialog();
    _asyncBusy = true;
    _mainWindow->setSuppressSavePopup(true);
    QPointer<QTcpSocket> sockPtr(socket);
    auto doneFlag = QSharedPointer<bool>::create(false);
    auto conn = QSharedPointer<QMetaObject::Connection>::create();

    QTimer* timeoutTimer = new QTimer(this);
    timeoutTimer->setSingleShot(true);

    auto finish = [this, sockPtr, id, sessionId, doneFlag, conn, timeoutTimer](bool timedOut) {
        if (*doneFlag) return;
        *doneFlag = true;
        QObject::disconnect(*conn);
        timeoutTimer->stop();
        timeoutTimer->deleteLater();
        _mainWindow->setSuppressSavePopup(false);
        _asyncBusy = false;

        if (timedOut) {
            _sendJsonRpcResult(sockPtr, id, _makeErrorToolResult(QStringLiteral("export_csv timed out.")), sessionId);
            return;
        }
        const QString exportDir = APLDataCache::get_singleton()->get_export_dir();
        QDir dir(exportDir);
        const QStringList csvFiles = dir.entryList(QStringList() << QStringLiteral("*.csv"), QDir::Files);
        QJsonObject out;
        out.insert(QStringLiteral("export_dir"), exportDir);
        out.insert(QStringLiteral("exists"), dir.exists());
        out.insert(QStringLiteral("csv_files_count"), csvFiles.size());
        out.insert(QStringLiteral("has_metadata_json"), QFile::exists(dir.filePath(QStringLiteral("metadata.json"))));
        _sendJsonRpcResult(sockPtr, id, _makeTextToolResult(out, !dir.exists()), sessionId);
    };

    *conn = connect(dlg->getAPLRead()->export_worker, &APLExportWorker::saveSuccess, this, [finish]() {
        finish(false);
    });
    connect(timeoutTimer, &QTimer::timeout, this, [finish]() { finish(true); });
    timeoutTimer->start(kAsyncTimeoutMs);

    QString err;
    if (!dlg->exportCsvNow(&err)) {
        *doneFlag = true;
        QObject::disconnect(*conn);
        timeoutTimer->stop();
        timeoutTimer->deleteLater();
        _mainWindow->setSuppressSavePopup(false);
        _asyncBusy = false;
        _sendJsonRpcResult(socket, id, _makeErrorToolResult(err), sessionId);
    }
}
