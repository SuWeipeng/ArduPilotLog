#include "APLMcpBridge.h"

#include <QCoreApplication>
#include <QEventLoop>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QTimer>
#include <QUrl>

#include <iostream>
#include <string>

int APLMcpBridge::run(int argc, char* argv[], int port)
{
    QCoreApplication app(argc, argv);
    QNetworkAccessManager nam;
    const QUrl endpoint(QStringLiteral("http://127.0.0.1:%1/mcp").arg(port));
    QByteArray sessionId;

    std::string line;
    while (std::getline(std::cin, line)) {
        // Trim CR/whitespace
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ' || line.back() == '\t')) {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }

        const QByteArray payload(line.data(), static_cast<qsizetype>(line.size()));

        QNetworkRequest req(endpoint);
        req.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
        req.setRawHeader("Accept", "application/json");
        if (!sessionId.isEmpty()) {
            req.setRawHeader("Mcp-Session-Id", sessionId);
        }

        QEventLoop loop;
        QTimer timeout;
        timeout.setSingleShot(true);
        QNetworkReply* reply = nam.post(req, payload);
        QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
        QObject::connect(&timeout, &QTimer::timeout, &loop, [&]() {
            reply->abort();
            loop.quit();
        });
        timeout.start(125000);
        loop.exec();

        const int httpStatus = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        const QByteArray respSession = reply->rawHeader("Mcp-Session-Id");
        if (!respSession.isEmpty()) {
            sessionId = respSession;
        }

        if (reply->error() != QNetworkReply::NoError && httpStatus == 0) {
            // 仅对带 id 的请求返回 JSON-RPC 错误；通知类静默跳过
            QJsonDocument inDoc = QJsonDocument::fromJson(payload);
            if (inDoc.isObject() && inDoc.object().contains(QStringLiteral("id"))) {
                QJsonObject errObj;
                errObj.insert(QStringLiteral("code"), -32000);
                errObj.insert(QStringLiteral("message"),
                              QStringLiteral("Cannot connect to ArduPilotLog MCP server at 127.0.0.1:%1 (%2). "
                                             "Please ensure ArduPilotLog is running with 'Enable MCP Server' checked.")
                                  .arg(port)
                                  .arg(reply->errorString()));
                QJsonObject resp;
                resp.insert(QStringLiteral("jsonrpc"), QStringLiteral("2.0"));
                resp.insert(QStringLiteral("id"), inDoc.object().value(QStringLiteral("id")));
                resp.insert(QStringLiteral("error"), errObj);
                const QByteArray outBytes = QJsonDocument(resp).toJson(QJsonDocument::Compact);
                std::cout << outBytes.constData() << "\n" << std::flush;
            }
        } else {
            const QByteArray body = reply->readAll().trimmed();
            if (!body.isEmpty() && httpStatus != 202) {
                std::cout << body.constData() << "\n" << std::flush;
            }
        }

        reply->deleteLater();
    }

    return 0;
}
