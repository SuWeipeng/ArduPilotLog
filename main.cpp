#include "mainwindow.h"
#include "src/APLMcpBridge.h"
#include <QApplication>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <cstring>

#define QCDEBUG_FILTER_RULES "MainWindowLog,APLDBLog,APLReadLog,DataAnalyzeLog,DialogLog,DialogLoadLog,DialogPythonLog,APLReadConfLog,APLDataCacheLog,APLRunPythonLog,McpServerLog"

static int readConfiguredMcpPort()
{
    QFile f(QStringLiteral("settings.json"));
    if (f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QJsonDocument doc = QJsonDocument::fromJson(f.readAll());
        if (doc.isObject()) {
            const int p = doc.object().value(QStringLiteral("mcp_port")).toInt(28765);
            if (p >= 1024 && p <= 65535) {
                return p;
            }
        }
    }
    return 28765;
}

int main(int argc, char *argv[])
{
    bool mcpBridge = false;
    bool startInTray = false;
    int bridgePort = -1;

    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--mcp-bridge") == 0) {
            mcpBridge = true;
        } else if (std::strcmp(argv[i], "--tray") == 0) {
            startInTray = true;
        } else if (std::strcmp(argv[i], "--port") == 0 && i + 1 < argc) {
            bridgePort = std::atoi(argv[++i]);
        }
    }

    if (mcpBridge) {
        if (bridgePort < 1024 || bridgePort > 65535) {
            bridgePort = readConfiguredMcpPort();
        }
        return APLMcpBridge::run(argc, argv, bridgePort);
    }

    QApplication a(argc, argv);
    a.setQuitOnLastWindowClosed(false);

    MainWindow w(nullptr, startInTray);

    APLLoggingCategoryRegister::instance()->setFilterRulesFromSettings(QCDEBUG_FILTER_RULES);
    w.setWindowTitle("ArduPilotLog");
    if (!startInTray) {
        w.show();
    }

    return a.exec();
}
