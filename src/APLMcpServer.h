#ifndef APLMCPSERVER_H
#define APLMCPSERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QHash>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonValue>
#include <QPointer>
#include "APLLoggingCategory.h"

Q_DECLARE_LOGGING_CATEGORY(MCP_SERVER_LOG)

class MainWindow;

class APLMcpServer : public QObject
{
    Q_OBJECT

public:
    explicit APLMcpServer(MainWindow* mainWindow, QObject* parent = nullptr);
    ~APLMcpServer();

    bool start(int port, QString* errOut = nullptr);
    void stop();
    bool isRunning() const;
    int  port() const { return _port; }
    QString endpointUrl() const;

signals:
    void runningChanged(bool running);

private slots:
    void _onNewConnection();
    void _onReadyRead();
    void _onDisconnected();

private:
    struct HttpRequest {
        QString method;
        QString path;
        QHash<QString, QString> headers;
        QByteArray body;
    };

    struct PendingAsync {
        QPointer<QTcpSocket> socket;
        QJsonValue rpcId;
        QString sessionId;
        bool active = false;
    };

    bool _tryParseHttpRequest(QByteArray& buffer, HttpRequest& req, bool& badRequest);
    void _handleHttpRequest(QTcpSocket* socket, const HttpRequest& req);
    void _sendHttpResponse(QTcpSocket* socket, int statusCode, const QByteArray& statusText,
                           const QByteArray& contentType, const QByteArray& body,
                           const QString& sessionId = QString());
    void _sendJsonRpcResult(QTcpSocket* socket, const QJsonValue& id, const QJsonObject& result,
                            const QString& sessionId);
    void _sendJsonRpcError(QTcpSocket* socket, const QJsonValue& id, int code, const QString& message,
                           const QString& sessionId);

    QJsonArray _buildToolsList() const;
    void _handleToolCall(QTcpSocket* socket, const QJsonValue& id, const QString& sessionId,
                         const QString& toolName, const QJsonObject& args);

    // Synchronous tool handlers
    QJsonObject _toolGetStatus();
    QJsonObject _toolListTables(const QJsonObject& args);
    QJsonObject _toolGetTableFields(const QJsonObject& args);
    QJsonObject _toolGetParams(const QJsonObject& args);
    QJsonObject _toolGetEvents(const QJsonObject& args);
    QJsonObject _toolQuerySeries(const QJsonObject& args);
    QJsonObject _toolPlotFields(const QJsonObject& args);
    QJsonObject _toolLoadConf(const QJsonObject& args);
    QJsonObject _toolSetTimeRange(const QJsonObject& args);
    QJsonObject _toolClearPlot();
    QJsonObject _toolCapturePlot(const QJsonObject& args);

    // Asynchronous tool handlers (reply once background worker finishes)
    void _toolOpenLogAsync(QTcpSocket* socket, const QJsonValue& id, const QString& sessionId, const QJsonObject& args);
    void _toolTrimLogAsync(QTcpSocket* socket, const QJsonValue& id, const QString& sessionId, const QJsonObject& args);
    void _toolExportDbAsync(QTcpSocket* socket, const QJsonValue& id, const QString& sessionId, const QJsonObject& args);
    void _toolExportCsvAsync(QTcpSocket* socket, const QJsonValue& id, const QString& sessionId);

    QJsonObject _makeTextToolResult(const QJsonObject& payload, bool isError = false) const;
    QJsonObject _makeErrorToolResult(const QString& message) const;
    QJsonObject _collectStatusObject() const;

    MainWindow* _mainWindow;
    QTcpServer* _server;
    int         _port;
    QString     _sessionId;
    QHash<QTcpSocket*, QByteArray> _buffers;
    bool        _asyncBusy;
};

#endif // APLMCPSERVER_H
