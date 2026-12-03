#include <QDebug>
#include <QtQml>
#include <QGuiApplication>
#include <QScreen>
#include <QTreeWidgetItem>
#include <QRandomGenerator>
#include <QSharedPointer>
#include <QMenu>
#include <QWidgetAction>
#include <QCheckBox>
#include <QSignalBlocker>
#include <QBuffer>
#include <QClipboard>
#include <QCoreApplication>
#include <QIcon>
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "src/APLRead.h"
#include "src/APLReadConf.h"
#include "src/APLDataCache.h"
#include "src/APLMcpServer.h"
#include "src/DataAnalyze.h"
#include "src/DataAnalyzeController.h"

APL_LOGGING_CATEGORY(MAIN_WINDOW_LOG,        "MainWindowLog")

#define ARRAY_SIZE(ARRAY) (sizeof(ARRAY) / sizeof(ARRAY[0]))

bool        MainWindow::_customPlot_hold_on;
bool        MainWindow::_X_axis_changed;
MainWindow* MainWindow::_instance;

static const char *rgDockWidgetNames[] = {
    "Data Analyze"
};

enum DockWidgetTypes {
    DATA_ANALYZE
};

MainWindow::MainWindow(QWidget *parent, bool startInTray)
    : QMainWindow(parent)
    , x_unit(0)
    , _dialog(new Dialog)
    , _dialog_load(new DialogLoad)
    , _dialog_python(new DialogPython)
    , _mTracerLine(nullptr)
    , _mTracerText(nullptr)
    , _genPyDB(new PythonExporter)
    , _genPyCSV(new PythonExporterCSV)
    , _mIsTracerEnabled(false)
    , _table("")
    , _field("")
    , _conf_plot(false)
    , _is_constant(false)
    , _replot(false)
    , _plotConf(false)
    , _action_bold(0x1<<0)
    , _color_idx(-1)
    , _splitAction(nullptr)
    , _ignoreDBCheckBox(nullptr)
    , _minimizeToTrayAction(nullptr)
    , _mcpEnabledAction(nullptr)
    , _trayMcpAction(nullptr)
    , _trayIcon(nullptr)
    , _trayMenu(nullptr)
    , _mcpServer(nullptr)
    , _minimizeToTray(false)
    , _trayHintShown(false)
    , _forceQuit(false)
    , _suppressSavePopup(false)
{
    qmlRegisterType<DataAnalyzeController>("ArduPilotLog.Controllers", 1, 0, "DataAnalyzeController");

    const QRect screenGeometry = QGuiApplication::primaryScreen()->availableGeometry();
    int screenWidth=screenGeometry.width();
    int screenHeight=screenGeometry.height();
    _ui.setupUi(this);
    this->resize(screenWidth/2, screenHeight/2);
    _buildCommonWidgets();
    _ui.splitter->setStretchFactor(0, 1);
    _ui.splitter->setStretchFactor(1, 4);
    _ui.splitter->setSizes({100,400});
    _ui.progressBar->setVisible(0);
    _ui.progressBar->setValue(0);
    _ui.progressBar->setRange(0,9999);
    initTreeWidget();
    _instance = this;

    QCustomPlot* customPlot = MainWindow::getMainWindow()->ui().customPlot;

    QFile settingsFile(QString("settings.json"));
    bool  table_split = false;
    bool  python_ingnore_db = false;
    if (settingsFile.exists()) {
        if (settingsFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QByteArray jsonData = settingsFile.readAll();
            settingsFile.close();

            QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData);
            if (jsonDoc.isNull() || !jsonDoc.isObject()) {
                qCDebug(DIALOG_LOG) << "Failed to create JSON doc or it's not a JSON object.";
            } else {
                QJsonObject jsonObj = jsonDoc.object();

                if (jsonObj.contains("table_split") && jsonObj["table_split"].isBool()) {
                    table_split = jsonObj["table_split"].toBool();
                }
                if (jsonObj.contains("python_ingnore_db") && jsonObj["python_ingnore_db"].isBool()) {
                    python_ingnore_db = jsonObj["python_ingnore_db"].toBool();
                }
            }
        }
    }
    // ==================== 跟踪器初始化 - 开始 ====================

    // 1. 创建竖线 mTracerLine
    _mTracerLine = new QCPItemStraightLine(customPlot);
    _mTracerLine->setPen(QPen(Qt::red, 1, Qt::DashLine)); // 设置画笔为红色虚线
    _mTracerLine->setVisible(false); // 初始时不可见
    _mFixedLines.clear();
    _mFixedTexts.clear();
    _x_us.clear();

    // 2. 创建文本标签 mTracerText
    _mTracerText = new QCPItemText(customPlot);
    _mTracerText->setLayer("overlay"); // 放置在最上层
    _mTracerText->setPen(QPen(Qt::black));
    _mTracerText->setBrush(QColor(240, 240, 240, 200)); // 半透明背景
    _mTracerText->setPadding(QMargins(5, 5, 5, 5));
    _mTracerText->setVisible(false); // 初始时不可见

    // 设置文本位置：X 跟随绘图坐标，Y 固定在图表区域顶部（不受 Y 轴正负范围影响）
    _mTracerText->position->setTypeX(QCPItemPosition::ptPlotCoords);
    _mTracerText->position->setTypeY(QCPItemPosition::ptAxisRectRatio);
    _mTracerText->position->setCoords(0.0, 0.04);
    _mTracerText->setPositionAlignment(Qt::AlignTop | Qt::AlignHCenter);
    _mTracerText->setTextAlignment(Qt::AlignCenter);
    _mTracerText->setFont(QFont(font().family(), 10));

    // 3. 连接 mouseMove 信号到我们的槽函数
    connect(customPlot, &QCustomPlot::mouseMove, this, &MainWindow::_onMouseMove);
    connect(customPlot, &QCustomPlot::mousePress, this, &MainWindow::_onMousePress);

    // ==================== 跟踪器初始化 - 结束 ====================

    // ==================== 创建带复选框的菜单项 - 开始 ====================

    // 1. 创建一个可勾选的 QAction
    QAction *tracerAction = new QAction("Show TimeUS", this);
    tracerAction->setCheckable(true);
    tracerAction->setChecked(false);

    // 2将这个 action 添加到 "Tools" 菜单
    _ui.menuTools->addAction(tracerAction);

    // 3. 连接 QCheckBox 的 toggled 信号到我们创建的槽
    connect(tracerAction, &QAction::toggled, this, &MainWindow::_onTracerToggled);

    // ==================== 创建带复选框的菜单项 - 结束 ====================

    // ==================== 创建带复选框的菜单项 - 开始 ====================

    // 1. 创建一个可勾选的 QAction
    QAction *splitAction = new QAction("Split Table", this);
    splitAction->setCheckable(true);
    splitAction->setChecked(table_split);
    _splitAction = splitAction;

    // 2将这个 action 添加到 "Tools" 菜单
    _ui.menuTools->addAction(splitAction);

    // 3. 连接 QCheckBox 的 toggled 信号到我们创建的槽
    connect(splitAction, &QAction::toggled, _dialog, &Dialog::split);

    // ==================== 创建带复选框的菜单项 - 结束 ====================

    // ==================== 创建带复选框的菜单项 - 开始 ====================

    // 1. 创建一个 QCheckBox
    QCheckBox *ignoreDBCheckBox = new QCheckBox("Python Ignore *.db", this);
    ignoreDBCheckBox->setStyleSheet("QCheckBox { padding-left: 15px; }");
    ignoreDBCheckBox->setChecked(python_ingnore_db);
    _ignoreDBCheckBox = ignoreDBCheckBox;

    // 2. 创建一个 QWidgetAction，它将作为 QCheckBox 的容器
    QWidgetAction *actionPythonIgnoreDB = new QWidgetAction(this);
    actionPythonIgnoreDB->setDefaultWidget(ignoreDBCheckBox);

    // 3. 将这个 action 添加到 "File" 菜单
    _ui.menuFile->insertAction(_ui.menuFile->actions().at(7), actionPythonIgnoreDB);

    // 4. 连接 QCheckBox 的 toggled 信号到我们创建的槽
    connect(ignoreDBCheckBox, &QCheckBox::toggled, _dialog, &Dialog::ignore_db);

    // ==================== 创建带复选框的菜单项 - 结束 ====================
    for(int i=0; i<10; i++){
        shapes[i] << QCPScatterStyle::ssCircle;
        shapes[i] << QCPScatterStyle::ssDisc;
        shapes[i] << QCPScatterStyle::ssDiamond;
        shapes[i] << QCPScatterStyle::ssCrossCircle;
        shapes[i] << QCPScatterStyle::ssPlusCircle;

        colors[i] << QColor(255, 0, 0);    // Red
        colors[i] << QColor(34, 139, 34);  // Green
        colors[i] << QColor(0, 0, 255);     // Blue
        colors[i] << QColor(160, 32, 240);  // Purple
        colors[i] << QColor(139, 35, 35);   // Brown
        colors[i] << QColor(255, 20, 147);  // Pink
        colors[i] << QColor(0, 104, 139);   // DeepSkyBlue
        colors[i] << QColor(255, 140, 0);   // Orange
        colors[i] << QColor(0, 139, 139);   // DarkCyan
        colors[i] << QColor(205, 149, 12);  // Gold
    }

    // ==================== Tools 菜单：托盘常驻与本地 MCP 开关 ====================
    _minimizeToTray = _dialog->get_minimize_to_tray();
    _ui.menuTools->addSeparator();

    _minimizeToTrayAction = new QAction("Minimize to Tray", this);
    _minimizeToTrayAction->setCheckable(true);
    _minimizeToTrayAction->setChecked(_minimizeToTray);
    _ui.menuTools->addAction(_minimizeToTrayAction);
    connect(_minimizeToTrayAction, &QAction::toggled, this, &MainWindow::_onMinimizeToTrayToggled);

    _mcpEnabledAction = new QAction("Enable MCP Server", this);
    _mcpEnabledAction->setCheckable(true);
    _mcpEnabledAction->setChecked(false);
    _ui.menuTools->addAction(_mcpEnabledAction);
    connect(_mcpEnabledAction, &QAction::toggled, this, &MainWindow::_onMcpToggled);

    _mcpServer = new APLMcpServer(this, this);
    _setupSystemTray();

    if (_dialog->get_mcp_enabled()) {
        _mcpEnabledAction->setChecked(true);
    } else {
        _updateMcpUiState();
    }

    connect(_ui.actionOpenArduPilotLog,  &QAction::triggered, _dialog, &Dialog::showFile);
    connect(_ui.actionLoad,  &QAction::triggered, _dialog_load, &DialogLoad::showFile);
    connect(_ui.actionLoadPy,  &QAction::triggered, _dialog_python, &DialogPython::showFile);
    connect(_ui.actionSaveDBFile,  &QAction::triggered, _dialog, &Dialog::saveFile);
    connect(_ui.actionExportCSV,  &QAction::triggered, _dialog->getAPLRead(), &APLRead::exportCSV);
    connect(_ui.actionTrim,  &QAction::triggered, _dialog, &Dialog::trim);
    connect(_ui.actiongenPyDB,  &QAction::triggered, this, &MainWindow::_generatePyDB);
    connect(_ui.actiongenPyCSV,  &QAction::triggered, this, &MainWindow::_generatePyCSV);
    connect(_dialog->getAPLRead(),  &APLRead::fileOpened, this, &MainWindow::_fileOpenedTrigger);
    connect(_dialog,  &Dialog::gotCSVDir, this, &MainWindow::_fileOpenedTrigger);
    connect(_dialog_load->getAPLReadConf(),  &APLReadConf::fileOpened, this, &MainWindow::_confOpenedTrigger);
    connect(_dialog,  &Dialog::saveSuccess, this, &MainWindow::_saveSuccessMessage);
    connect(_dialog->getAPLRead()->export_worker,  &APLExportWorker::saveSuccess, this, &MainWindow::_saveSuccessMessage);
    if (!startInTray) {
        emit(_ui.actionOpenArduPilotLog->triggered());
    }
}

MainWindow::~MainWindow()
{
    if (_mcpServer) {
        _mcpServer->stop();
    }
    if (_trayIcon) {
        _trayIcon->hide();
    }
    delete _dialog;
    delete _dialog_load;
    delete _dialog_python;
    delete _genPyDB;
    delete _genPyCSV;
}

void MainWindow::closeEvent(QCloseEvent * event)
{
    if (!_forceQuit && _minimizeToTray && _trayIcon && _trayIcon->isVisible()) {
        for (int i = 0, end = ARRAY_SIZE(rgDockWidgetNames); i < end; i++) {
            const char* pDockWidgetName = rgDockWidgetNames[i];
            APLDockWidget* dockWidget = _mapName2DockWidget.value(pDockWidgetName, nullptr);
            if (dockWidget && dockWidget->isVisible()) {
                dockWidget->hide();
                if (QAction* act = _mapName2Action.value(pDockWidgetName, nullptr)) {
                    act->setChecked(false);
                }
            }
        }
        hide();
        event->ignore();
        if (!_trayHintShown) {
            _trayHintShown = true;
            _trayIcon->showMessage(tr("ArduPilotLog"),
                                   tr("Minimized to system tray. Double-click the tray icon to restore, or right-click to quit."),
                                   QSystemTrayIcon::Information, 2500);
        }
        return;
    }

    if (_mcpServer) {
        _mcpServer->stop();
    }
    if (_trayIcon) {
        _trayIcon->hide();
    }
    for (int i = 0, end = ARRAY_SIZE(rgDockWidgetNames); i < end; i++) {
        const char* pDockWidgetName = rgDockWidgetNames[i];
        APLDockWidget* dockWidget = _mapName2DockWidget.value(pDockWidgetName, nullptr);
        if (dockWidget && dockWidget->isVisible()) {
            dockWidget->closeEvent(event);
        }
    }
    QMainWindow::closeEvent(event);
    qApp->quit();
}

void MainWindow::_setupSystemTray(void)
{
    if (!QSystemTrayIcon::isSystemTrayAvailable()) {
        return;
    }

    _trayMenu = new QMenu(this);

    QAction* toggleWinAct = _trayMenu->addAction(tr("Show / Hide Window"));
    connect(toggleWinAct, &QAction::triggered, this, &MainWindow::_toggleWindowVisibility);

    QAction* openLogAct = _trayMenu->addAction(tr("Open ArduPilotLog..."));
    connect(openLogAct, &QAction::triggered, this, [this]() {
        if (!isVisible()) {
            showNormal();
            raise();
            activateWindow();
        }
        _ui.actionOpenArduPilotLog->trigger();
    });

    _trayMenu->addSeparator();

    _trayMcpAction = new QAction(tr("Enable MCP Server"), this);
    _trayMcpAction->setCheckable(true);
    _trayMcpAction->setChecked(false);
    _trayMenu->addAction(_trayMcpAction);
    connect(_trayMcpAction, &QAction::toggled, this, [this](bool checked) {
        if (_mcpEnabledAction && _mcpEnabledAction->isChecked() != checked) {
            _mcpEnabledAction->setChecked(checked);
        }
    });

    QAction* copyHttpAct = _trayMenu->addAction(tr("Copy MCP Config (HTTP)"));
    connect(copyHttpAct, &QAction::triggered, this, &MainWindow::_copyMcpHttpConfig);

    QAction* copyStdioAct = _trayMenu->addAction(tr("Copy MCP Config (stdio bridge)"));
    connect(copyStdioAct, &QAction::triggered, this, &MainWindow::_copyMcpStdioConfig);

    _trayMenu->addSeparator();

    QAction* quitAct = _trayMenu->addAction(tr("Quit"));
    connect(quitAct, &QAction::triggered, this, &MainWindow::requestForceQuit);

    _trayIcon = new QSystemTrayIcon(QIcon(":/res/resources/icons/a05.ico"), this);
    _trayIcon->setContextMenu(_trayMenu);
    connect(_trayIcon, &QSystemTrayIcon::activated, this, &MainWindow::_onTrayActivated);
    _trayIcon->show();
}

void MainWindow::_updateMcpUiState(void)
{
    const bool running = _mcpServer && _mcpServer->isRunning();
    const int port = running ? _mcpServer->port() : _dialog->get_mcp_port();
    const QString label = running
                              ? QString("Enable MCP Server (127.0.0.1:%1)").arg(port)
                              : QString("Enable MCP Server (127.0.0.1:%1 - Stopped)").arg(port);

    if (_mcpEnabledAction) {
        QSignalBlocker blocker(_mcpEnabledAction);
        _mcpEnabledAction->setChecked(running);
        _mcpEnabledAction->setText(label);
    }
    if (_trayMcpAction) {
        QSignalBlocker blocker(_trayMcpAction);
        _trayMcpAction->setChecked(running);
        _trayMcpAction->setText(label);
    }
    if (_trayIcon) {
        _trayIcon->setToolTip(running
                                  ? QString("ArduPilotLog - MCP Running (%1)").arg(_mcpServer->endpointUrl())
                                  : QString("ArduPilotLog"));
    }
}

void MainWindow::_onMinimizeToTrayToggled(bool checked)
{
    _minimizeToTray = checked;
    _dialog->setMinimizeToTray(checked);
}

void MainWindow::_onMcpToggled(bool checked)
{
    if (!_mcpServer) return;

    if (checked) {
        QString err;
        if (!_mcpServer->start(_dialog->get_mcp_port(), &err)) {
            _updateMcpUiState();
            _dialog->setMcpEnabled(false);
            QMessageBox::warning(this, tr("MCP Server Error"),
                                 tr("Failed to start MCP Server on 127.0.0.1:%1:\n%2")
                                     .arg(_dialog->get_mcp_port())
                                     .arg(err));
            return;
        }
        _dialog->setMcpEnabled(true);
    } else {
        _mcpServer->stop();
        _dialog->setMcpEnabled(false);
    }
    _updateMcpUiState();
}

void MainWindow::_onTrayActivated(QSystemTrayIcon::ActivationReason reason)
{
    if (reason == QSystemTrayIcon::DoubleClick || reason == QSystemTrayIcon::Trigger) {
        showNormal();
        raise();
        activateWindow();
    }
}

void MainWindow::_toggleWindowVisibility()
{
    if (isVisible() && !isMinimized()) {
        hide();
    } else {
        showNormal();
        raise();
        activateWindow();
    }
}

void MainWindow::_copyMcpHttpConfig()
{
    const int port = (_mcpServer && _mcpServer->isRunning()) ? _mcpServer->port() : _dialog->get_mcp_port();
    const QString cfg = QString(
        "{\n"
        "  \"mcpServers\": {\n"
        "    \"ardupilotlog\": {\n"
        "      \"type\": \"streamableHttp\",\n"
        "      \"url\": \"http://127.0.0.1:%1/mcp\"\n"
        "    }\n"
        "  }\n"
        "}").arg(port);
    if (QClipboard* cb = QGuiApplication::clipboard()) {
        cb->setText(cfg);
    }
    if (_trayIcon && _trayIcon->isVisible()) {
        _trayIcon->showMessage(tr("ArduPilotLog MCP"),
                               tr("Copied Streamable HTTP MCP config (port %1) to clipboard.").arg(port),
                               QSystemTrayIcon::Information, 2000);
    }
}

void MainWindow::_copyMcpStdioConfig()
{
    const int port = (_mcpServer && _mcpServer->isRunning()) ? _mcpServer->port() : _dialog->get_mcp_port();
    const QString exePath = QDir::fromNativeSeparators(QCoreApplication::applicationFilePath());
    const QString cfg = QString(
        "{\n"
        "  \"mcpServers\": {\n"
        "    \"ardupilotlog\": {\n"
        "      \"command\": \"%1\",\n"
        "      \"args\": [\"--mcp-bridge\", \"--port\", \"%2\"]\n"
        "    }\n"
        "  }\n"
        "}").arg(exePath).arg(port);
    if (QClipboard* cb = QGuiApplication::clipboard()) {
        cb->setText(cfg);
    }
    if (_trayIcon && _trayIcon->isVisible()) {
        _trayIcon->showMessage(tr("ArduPilotLog MCP"),
                               tr("Copied stdio bridge MCP config (port %1) to clipboard.").arg(port),
                               QSystemTrayIcon::Information, 2000);
    }
}

void MainWindow::requestForceQuit()
{
    _forceQuit = true;
    close();
}

void MainWindow::_buildCommonWidgets(void)
{
    // Populate widget menu
    for (int i = 0, end = ARRAY_SIZE(rgDockWidgetNames); i < end; i++) {

        const char* pDockWidgetName = rgDockWidgetNames[i];

        // Add to menu
        QAction* action = new QAction(pDockWidgetName, this);
        action->setCheckable(true);
        action->setData(i);
        connect(action, &QAction::triggered, this, &MainWindow::_showDockWidgetAction);
        _ui.menuTools->addAction(action);
        _mapName2Action[pDockWidgetName] = action;
    }
}

void MainWindow::_showDockWidgetAction(bool show)
{
    QAction* action = qobject_cast<QAction*>(QObject::sender());
    Q_ASSERT(action);
    _showDockWidget(rgDockWidgetNames[action->data().toInt()], show);
}

/// Shows or hides the specified dock widget, creating if necessary
void MainWindow::_showDockWidget(const QString& name, bool show)
{
    // Create the inner widget if we need to
    APLDockWidget* dockWidget = _mapName2DockWidget.value(name, nullptr);
    if (!dockWidget) {
        if (!_createInnerDockWidget(name)) {
            qWarning() << "Trying to load non existent widget:" << name;
            return;
        }
        dockWidget = _mapName2DockWidget.value(name, nullptr);
    } else {
        if (name.compare(rgDockWidgetNames[0]) == 0) {
            requestTableList();
        }
    }
    if (!dockWidget) {
        return;
    }
    dockWidget->setVisible(show);
    if (QAction* action = _mapName2Action.value(name, nullptr)) {
        action->setChecked(show);
    }
}

/// Creates the specified inner dock widget and adds to the QDockWidget
bool MainWindow::_createInnerDockWidget(const QString& widgetName)
{
    APLDockWidget* widget = nullptr;
    QAction *action = _mapName2Action.value(widgetName, nullptr);
    if (action) {
        switch (action->data().toInt()) {
            case DATA_ANALYZE:
                widget = new DataAnalyze(widgetName, action, this);
                break;
        }
        if (widget) {
            _mapName2DockWidget[widgetName] = widget;
        }
    }
    return widget != nullptr;
}

void MainWindow::setSplitActionVisible(bool visible)
{
    if (_splitAction) {
        _splitAction->setVisible(visible);
    }
}

void MainWindow::setIgnoreDBChecked(bool checked)
{
    if (_ignoreDBCheckBox) {
        QSignalBlocker blocker(_ignoreDBCheckBox);
        _ignoreDBCheckBox->setChecked(checked);
    }
}

void MainWindow::setSplitCheckedWithoutReopen(bool checked)
{
    if (_splitAction) {
        QSignalBlocker blocker(_splitAction);
        _splitAction->setChecked(checked);
    }
    QVariantMap updates;
    updates.insert(QStringLiteral("table_split"), checked);
    _dialog->_updateSettingsJson(updates);
}

bool MainWindow::plotSeriesFromMcp(const QString& table,
                                   const QString& field,
                                   int offsetX,
                                   double offsetY,
                                   double scale,
                                   int lineStyle,
                                   int colorIdx)
{
    if (!_findTable(table)) {
        return false;
    }
    if (!_dialog->get_csv_mode() && !_findField(table, field)) {
        return false;
    }
    if (_dialog->get_csv_mode() && !getFieldList(table).contains(field)) {
        return false;
    }

    const int beforeCount = _ui.customPlot->graphCount();
    const bool useExplicitColor = (colorIdx >= 0 && colorIdx < colors[0].size());
    const bool prevConfPlot = _conf_plot;
    if (useExplicitColor) {
        _conf_plot = true;
    }
    plotGraph(table, field, offsetX, offsetY, scale, lineStyle,
              useExplicitColor ? colorIdx : 0, true, true);
    _conf_plot = prevConfPlot;
    return _ui.customPlot->graphCount() > beforeCount;
}

bool MainWindow::loadConfFile(const QString& confPath, QString* errOut)
{
    if (confPath.isEmpty()) {
        if (errOut) *errOut = QStringLiteral("conf path is empty.");
        return false;
    }
    QFile file(confPath);
    if (!file.exists() || !file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        if (errOut) *errOut = QStringLiteral("Cannot open .conf file: ") + confPath;
        return false;
    }

    QStringList lines;
    QTextStream in(&file);
    while (!in.atEnd()) {
        const QString line = in.readLine().trimmed();
        if (line.isEmpty() || line.startsWith('#')) {
            continue;
        }
        lines << line;
    }
    file.close();

    _conf = lines;
    _conf_plot = true;
    clear_alreadyPloted();
    plotConf(_conf);
    return true;
}

void MainWindow::setViewTimeRange(double startSec, double endSec, bool rescaleY)
{
    QCustomPlot* cp = _ui.customPlot;
    cp->xAxis->setRange(startSec, endSec);

    if (rescaleY && cp->graphCount() > 0) {
        bool foundAny = false;
        double minY = 1e300;
        double maxY = -1e300;
        for (int i = 0; i < cp->graphCount(); ++i) {
            QCPGraph* g = cp->graph(i);
            if (!g || !g->visible()) continue;
            auto data = g->data();
            for (auto it = data->findBegin(startSec); it != data->findEnd(endSec); ++it) {
                if (it->key < startSec || it->key > endSec) continue;
                if (it->value < minY) minY = it->value;
                if (it->value > maxY) maxY = it->value;
                foundAny = true;
            }
        }
        if (foundAny) {
            double margin = (maxY - minY) * 0.05;
            if (margin <= 0.0) margin = 1.0;
            cp->yAxis->setRange(minY - margin, maxY + margin);
        } else {
            cp->yAxis->rescale();
        }
    }
    cp->replot();
}

QByteArray MainWindow::capturePlotPng(int width, int height)
{
    QPixmap pixmap = _ui.customPlot->toPixmap(width, height);
    QByteArray bytes;
    QBuffer buffer(&bytes);
    if (buffer.open(QIODevice::WriteOnly)) {
        pixmap.save(&buffer, "PNG");
        buffer.close();
    }
    return bytes;
}

void MainWindow::_fileOpenedTrigger()
{
    x_unit = 0;

    if (_dialog->get_csv_mode()) {
        QStringList csvNames = _dialog->got_csvFileNames();
        QTreeWidgetItem* groupItem;
        bool time_catched = false;

        _groupName.clear();

        for (const auto& fileName : csvNames) {
            QFileInfo fileInfo(fileName);
            QString table_name = fileInfo.completeBaseName();
            _groupName << QString("%1").arg(table_name);
            groupItem = new QTreeWidgetItem(_ui.treeWidget, QStringList(table_name));

            // 获取CSV字段名列表
            QStringList fieldNames = _dialog->got_csvFieldNames(fileName);
            if (!time_catched && !fieldNames.isEmpty()) {
                time_catched = true;
                if (fieldNames.first().compare("TimeMS", Qt::CaseInsensitive) == 0) {
                    x_unit = 1;
                }
            }

            // 为每个字段名创建一个子节点
            for (const QString& fieldName : fieldNames) {
                QTreeWidgetItem *item = new QTreeWidgetItem(groupItem, QStringList(fieldName));
                item->setCheckState(0, Qt::Unchecked);
                groupItem->addChild(item);
            }
        }

        requestTableList();

        QMap<QString, QStringList> data;
        for (int i = 0; i < _groupName.size(); ++i) {
            data.insert(_groupName.at(i), getFieldList(_groupName.at(i)));
        }
        emit dataReady(data);
        return;
    }
    QTreeWidgetItem* groupItem;
    int GroupCount     = APLDataCache::get_singleton()->getTableNum();
    int ItemCount      = 0;
    int treeGroupCount = 0;
    bool time_catched  = false;

    _groupName.clear();

    for(int i = 0; i < GroupCount; i++){
        _groupName << QString("%1").arg(APLDataCache::get_singleton()->getTableName(i));
        treeGroupCount++;
    }

    for(int i = 0; i < treeGroupCount; i++){
        QString table_name = _groupName.at(i);
        QString base_name  = APLDataCache::get_singleton()->splitBaseName(table_name);
        ItemCount = APLDataCache::get_singleton()->getItemCount(table_name);

        if (!time_catched && ItemCount > 0) {
            time_catched = true;
            if(APLDataCache::get_singleton()->getItemName(table_name, 0).compare("TimeMS", Qt::CaseInsensitive) == 0) {
                x_unit = 1;
            }
        }

        QTreeWidgetItem* fieldParent;

        if (!base_name.isEmpty()) {
            /* Split Table 分组：树上按“原始消息名 → 实例号 → 字段”显示，
             * 内部表名仍为 基名+实例号（如 BARO0），绘图/导出不受影响 */
            QString instance_name = table_name.mid(base_name.length());

            groupItem = _ui.treeWidget->findItems(base_name, Qt::MatchCaseSensitive).value(0);
            if (!groupItem) {
                groupItem = new QTreeWidgetItem(_ui.treeWidget, QStringList(base_name));
            }

            QTreeWidgetItem* instanceItem = NULL;
            for (int k = 0; k < groupItem->childCount(); k++) {
                if (groupItem->child(k)->text(0) == instance_name) {
                    instanceItem = groupItem->child(k);
                    break;
                }
            }
            if (!instanceItem) {
                instanceItem = new QTreeWidgetItem(groupItem, QStringList(instance_name));
                groupItem->addChild(instanceItem);
            }

            fieldParent = instanceItem;
        } else {
            groupItem = new QTreeWidgetItem(_ui.treeWidget,QStringList(table_name));
            fieldParent = groupItem;
        }

        for (int j = 0; j < ItemCount; j++)
        {
            QTreeWidgetItem *item=new QTreeWidgetItem(fieldParent,QStringList(APLDataCache::get_singleton()->getItemName(table_name, j)));
            item->setCheckState(0, Qt::Unchecked);
            fieldParent->addChild(item);
        }
    }

    requestTableList();

    QMap<QString, QStringList> data;
    for(int i = 0; i < _groupName.size(); ++i) {
        data.insert(_groupName.at(i), getFieldList(_groupName.at(i)));
    }
    emit dataReady(data);
}

void MainWindow::requestTableList()
{
    /* 发送真实表名（Split Table 开启时为 BARO0/BARO1 这类拆分名），不读树顶层的分组显示名 */
    for(int i=0; i<_groupName.size(); i++){
        emit treeWidgetAddItem(_groupName.at(i));
    }
}

/* 按真实表名取字段列表：bin 模式来自缓存，CSV 模式来自文件表头。
 * 树按“基名→实例号→字段”分组显示后，不能再按树顶层文本查字段，
 * Data Analyze 面板等需要真实表名到字段的映射时统一走这里 */
QStringList MainWindow::getFieldList(const QString& table)
{
    if (table.isEmpty()) {
        return QStringList();
    }

    if (_dialog->get_csv_mode()) {
        const int index = _groupName.indexOf(table);
        const QStringList csvFileNames = _dialog->got_csvFileNames();
        if (index < 0 || index >= csvFileNames.size()) {
            return QStringList();
        }
        return _dialog->got_csvFieldNames(csvFileNames.at(index));
    }

    APLDataCache* cache = APLDataCache::get_singleton();
    return cache ? cache->getTableHeaders(table) : QStringList();
}

void MainWindow::_plotGraph(QTreeWidgetItem *item, int column)
{
    QTreeWidgetItem*   parent = item->parent();
    QCustomPlot*       customPlot = MainWindow::getMainWindow()->ui().customPlot;
    int                index;

    if(NULL==parent) return;

    /* Split Table 分组时字段项挂在实例号节点下（顶层为基名），真实表名 = 基名 + 实例号 */
    QTreeWidgetItem* grandparent = parent->parent();
    _table = grandparent ? (grandparent->text(column) + parent->text(column))
                         : parent->text(column);

    index = parent->indexOfChild(item);
    _field = parent->child(index)->text(column);

    plotGraph(_table,
              _field,
              0,
              0,
              1,
              0,
              0,
              0,
              true);

    customPlot->replot();
}

void MainWindow::_removeGraph(QTreeWidgetItem *item, int column)
{
    QTreeWidgetItem*   parent = item->parent();
    QCustomPlot*       customPlot = MainWindow::getMainWindow()->ui().customPlot;
    int                index;

    if (NULL == parent) return;

    /* 与 _plotGraph 一致：分组时真实表名 = 基名 + 实例号 */
    QTreeWidgetItem* grandparent = parent->parent();
    _table = grandparent ? (grandparent->text(column) + parent->text(column))
                         : parent->text(column);

    index = parent->indexOfChild(item);
    _field = parent->child(index)->text(column);

    QString remove_target = QString("%1.%2").arg(_table, _field);

    if (!_alreadyPloted.contains(remove_target)) {
        return;
    }

    _alreadyPloted.removeOne(remove_target);

    // 精准移除目标曲线，不清空重绘其余曲线，保留其他曲线颜色与当前缩放视角
    for (int i = customPlot->graphCount() - 1; i >= 0; --i) {
        QCPGraph* g = customPlot->graph(i);
        if (g && g->name() == remove_target) {
            customPlot->removeGraph(g);
            break;
        }
    }

    if (_alreadyPloted.isEmpty() || customPlot->graphCount() == 0) {
        clear_alreadyPloted();
        customPlot->legend->setVisible(false);
    }

    customPlot->replot();
}

void MainWindow::clearGraph()
{
    clear_alreadyPloted();
    clearFixedMarkers();
    _ui.customPlot->legend->setVisible(false);
    _ui.customPlot->clearGraphs();
    _ui.customPlot->replot();
    _clearTreeWidget(_ui.treeWidget);
}

void MainWindow::clearGraphNotTree()
{
    clear_alreadyPloted();
    clearFixedMarkers();
    _ui.customPlot->legend->setVisible(false);
    _ui.customPlot->clearGraphs();
    _ui.customPlot->replot();
//    _clearTreeWidget(_ui.treeWidget);
}

void MainWindow::_resetGraph()
{
    _action_bold = (0x1<<0);
    _ui.customPlot->axisRect()->setRangeZoomAxes(_ui.customPlot->xAxis, _ui.customPlot->yAxis);
    _ui.customPlot->rescaleAxes();
    _ui.customPlot->replot();
}

void MainWindow::_zoomX()
{
    _action_bold = (0x1<<1);
    _ui.customPlot->axisRect()->setRangeZoomAxes(_ui.customPlot->xAxis, NULL);
}

void MainWindow::_zoomY()
{
    _action_bold = (0x1<<2);
    _ui.customPlot->axisRect()->setRangeZoomAxes(NULL, _ui.customPlot->yAxis);
}

void MainWindow::_zoomAll()
{
    _action_bold = (0x1<<3);
    _ui.customPlot->axisRect()->setRangeZoomAxes(_ui.customPlot->xAxis, _ui.customPlot->yAxis);
}

void MainWindow::on_customPlot_customContextMenuRequested()
{
    QFont ft;
    QMenu *menu=new QMenu(_ui.customPlot);
    menu->setAttribute(Qt::WA_DeleteOnClose);

    // Clear graph
    QAction* pClearGraph = new QAction(tr("Clear"), menu);
    connect(pClearGraph, &QAction::triggered, this, &MainWindow::clearGraph);
    menu->addAction(pClearGraph);
    // Reset graph
    QAction* pResetGraph = new QAction(tr("Reset graph"), menu);
    ft.setBold((_action_bold & 0x1) != 0);
    pResetGraph->setFont(ft);
    connect(pResetGraph, &QAction::triggered, this, &MainWindow::_resetGraph);
    menu->addAction(pResetGraph);
    // Zoom X
    QAction* pZoomX = new QAction(tr("zoom X"), menu);
    ft.setBold((_action_bold & 0x2) != 0);
    pZoomX->setFont(ft);
    connect(pZoomX, &QAction::triggered, this, &MainWindow::_zoomX);
    menu->addAction(pZoomX);
    // Zoom Y
    QAction* pZoomY = new QAction(tr("zoom Y"), menu);
    ft.setBold((_action_bold & 0x4) != 0);
    pZoomY->setFont(ft);
    connect(pZoomY, &QAction::triggered, this, &MainWindow::_zoomY);
    menu->addAction(pZoomY);
    // Zoom All
    QAction* pZoomAll = new QAction(tr("Zoom All"), menu);
    ft.setBold((_action_bold & 0x8) != 0);
    pZoomAll->setFont(ft);
    connect(pZoomAll, &QAction::triggered, this, &MainWindow::_zoomAll);
    menu->addAction(pZoomAll);
    menu->exec(QCursor::pos());
}

void MainWindow::_saveSuccessMessage(){
    if (_suppressSavePopup) {
        return;
    }
    QMessageBox::information(this,tr("Information"),tr("Save success"));
}

void MainWindow::initTreeWidget(){
    _ui.treeWidget->setColumnCount(1);
    _ui.treeWidget->setHeaderLabel(tr("ArduPilot Log"));
    _ui.treeWidget->setHeaderHidden(true);
    /* 默认缩进较大，Split Table 分组（基名→实例号→字段）到第三层会缩得太远，调小 */
    _ui.treeWidget->setIndentation(10);

    connect(_ui.treeWidget, &QTreeWidget::itemChanged, this, &MainWindow::itemChangedSlot);
}

void MainWindow::clearLoadedTables()
{
    _ui.treeWidget->clear();
    _groupName.clear();
}

bool MainWindow::isTopItem(QTreeWidgetItem *item)
{
    if(!item) return false;
    if(!item->parent()) return true;
    return false;
}

void MainWindow::setChildCheckState(QTreeWidgetItem *item, Qt::CheckState cs, int column)
{
    if(!item) return;
    for (int i=0;i<item->childCount();i++)
    {
        QTreeWidgetItem* child=item->child(i);
        if(child->childCount()>0) {
            /* 分组节点（如实例号层）：递归向下设置叶子字段 */
            setChildCheckState(child, cs, column);
        }
        else if(child->checkState(0)!=cs)
        {
            child->setCheckState(0, cs);
        }
    }
    setParentCheckState(item->parent(), column);
}

void MainWindow::setParentCheckState(QTreeWidgetItem *item, int column)
{
    if(!item) return;
    int selectedCount=0;
    int childCount = item->childCount();

    if(_plotConf){
        clear_alreadyPloted();
        _ui.customPlot->legend->setVisible(false);
        _ui.customPlot->clearGraphs();
        _ui.customPlot->replot();
        _plotConf = false;
    }

    for (int i=0;i<childCount;i++)
    {
        QTreeWidgetItem* child= item->child(i);
        if(child->childCount()>0) {
            /* 分组节点（如实例号层）：递归汇总其下叶子状态，节点本身不参与绘图 */
            setParentCheckState(child, column);
            if(child->checkState(column)==Qt::Checked)
            {
                selectedCount++;
            }
        }
        else if(child->checkState(column)==Qt::Checked)
        {
            selectedCount++;
            _plotGraph(item->child(i), column);
        } else {
            _removeGraph(item->child(i), column);
        }
    }

    Qt::CheckState newState;
    if(selectedCount == 0) {
        newState = Qt::Unchecked;
    } else if (selectedCount == childCount) {
        newState = Qt::Checked;
    } else {
        newState = Qt::PartiallyChecked;
    }
    /* 状态未变化时不重复设置，避免 itemChanged 重入；
     * 顶层根表名节点不设复选框，只作为纯分组显示 */
    if(!isTopItem(item) && item->checkState(column)!=newState)
    {
        item->setCheckState(column,newState);
    }

    if(selectedCount > 0) {
        if (!_ui.actiongenPyDB->isVisible() && !_dialog->get_csv_mode()) {
            _ui.actiongenPyDB->setVisible(true);
        }
        if (!_ui.actiongenPyCSV->isVisible()) {
            _ui.actiongenPyCSV->setVisible(true);
        }
    }
}

void MainWindow::itemChangedSlot(QTreeWidgetItem *item, int column)
{
    /* 顶层表/基名节点与实例号节点同样级联：勾选即设置其下全部叶子字段 */
    if(Qt::PartiallyChecked!=item->checkState(column)){
        setChildCheckState(item,item->checkState(column), column);
    }

    if(Qt::PartiallyChecked==item->checkState(column)){
        if(item->parent() && !isTopItem(item->parent())){
            item->parent()->setCheckState(column,Qt::PartiallyChecked);
        }
    }
}

void MainWindow::_clearTreeWidget(QTreeWidget *treeWidget)
{
    for(int i=0; i<treeWidget->topLevelItemCount(); i++){
        QTreeWidgetItem* group = treeWidget->topLevelItem(i);
        for (int j=0; j < group->childCount(); j++)
        {
            QTreeWidgetItem* child=group->child(j);
            if(child->childCount()>0) {
                /* Split Table 分组：实例号节点下还有一层字段 */
                for (int k=0; k < child->childCount(); k++)
                {
                    child->child(k)->setCheckState(0, Qt::Unchecked);
                }
            } else {
                child->setCheckState(0, Qt::Unchecked);
            }
        }
    }
}

void
MainWindow::plotGraph(QString tables,
                      QString fields,
                      int     offsetX,
                      double  offsetY,
                      double  scale,
                      int     linestyle,
                      int     color,
                      bool    visible,
                      bool    from)
{
    bool getXSuccess = false;
    bool getYSuccess = false;
    static bool from_last = from;

    if(!from_last && from){
        clear_alreadyPloted();
        _ui.customPlot->legend->setVisible(false);
        _ui.customPlot->clearGraphs();
        _ui.customPlot->replot();
        _color_idx = -1;
    }
    from_last = from;

    QCustomPlot* customPlot = MainWindow::getMainWindow()->ui().customPlot;

    QString plot_target = QString("%1.%2").arg(tables, fields);

    if(_is_constant){
        plot_target = QString("const: %1").arg(_constant_value);
    }

    if (!_alreadyPloted.contains(plot_target)) {
        _alreadyPloted << plot_target;
    } else {
        _is_constant = false;
        return;
    }

    if (visible || from) {
        const bool hadGraphsBefore = (customPlot->graphCount() > 0);
        if (from) {
            _color_idx++;
        }
        qCDebug(MAIN_WINDOW_LOG) << "from: " << from << "target: " << plot_target;

        int length = 0;
        QVector<double> x_us, y;

        if (_dialog->get_csv_mode()) {
            const int tableIdx = _groupName.indexOf(tables);
            const QStringList csvFileNames = _dialog->got_csvFileNames();
            if (tableIdx < 0 || tableIdx >= csvFileNames.size()) {
                _alreadyPloted.removeOne(plot_target);
                _is_constant = false;
                return;
            }
            const QString csvFileName = csvFileNames[tableIdx];
            const QStringList csvHeaders = _dialog->got_csvFieldNames(csvFileName);
            if (csvHeaders.isEmpty()) {
                _alreadyPloted.removeOne(plot_target);
                _is_constant = false;
                return;
            }
            const QString xField = csvHeaders.first();
            QStringList reqFields;
            reqFields << xField;
            if (!_is_constant && fields != xField) {
                reqFields << fields;
            }
            const QMap<QString, QStringList> cols = _dialog->got_csvMultipleFieldData(csvFileName, reqFields);
            const QStringList xStrList = cols.value(xField);
            length = xStrList.size();
            x_us.reserve(length);
            for (const auto& str : xStrList) {
                double data = str.toDouble();
                _processData(data, offsetX);
                x_us << data;
            }
            getXSuccess = (length > 0);

            if (_is_constant) {
                y.fill(_constant_value, length);
                getYSuccess = (length > 0);
            } else {
                const QStringList yStrList = cols.value(fields);
                y.reserve(yStrList.size());
                for (const auto& str : yStrList) {
                    double data = str.toDouble();
                    _processData(data, offsetY, scale);
                    y << data;
                }
                getYSuccess = (y.size() == length && length > 0);
            }
        } else {
            length = APLDataCache::get_singleton()->getLen(tables, fields);
            x_us.resize(length);
            y.resize(length);
            getXSuccess = APLDataCache::get_singleton()->getData(tables, x_unit == 1 ? QString("TimeMS") : QString("TimeUS"), length, x_us, offsetX);
            if (_is_constant) {
                y.fill(_constant_value, length);
                getYSuccess = (length > 0);
            } else {
                getYSuccess = APLDataCache::get_singleton()->getData(tables, fields, length, y, offsetY, scale);
            }
        }

        _is_constant = false;

        customPlot->addGraph();
        if (getXSuccess && getYSuccess) {
            QVector<double> x_seconds(length);
            const double divisor = (x_unit == 1) ? 1000.0 : 1000000.0;
            for (int i = 0; i < length; ++i) {
                x_seconds[i] = x_us[i] / divisor;
            }
            customPlot->graph()->setData(x_seconds, y);
        } else {
            if (!getXSuccess)
                qCDebug(MAIN_WINDOW_LOG) << "getData X Error";
            if (!getYSuccess)
                qCDebug(MAIN_WINDOW_LOG) << "getData Y Error";
        }

        customPlot->legend->setVisible(true);
        customPlot->legend->setFont(QFont("Helvetica", 9));
        customPlot->legend->setRowSpacing(-3);
        customPlot->graph()->setName(plot_target);

        _lineStyle(linestyle, color, from);

        // === 动态时间刻度格式化 ===
        QSharedPointer<QCPAxisTickerTime> timeTicker(new QCPAxisTickerTime);
        customPlot->xAxis->setTicker(timeTicker);

        // 仅在首次绘图、.conf 加载或 DataAnalyze 重绘时全轴复位；
        // 点选叠绘已有图线时保持用户当前的 X 缩放窗口，仅自适应 Y 轴
        if (!hadGraphsBefore || _conf_plot || !from) {
            customPlot->rescaleAxes();
        } else {
            customPlot->yAxis->rescale();
        }

        QCPRange xRange = customPlot->xAxis->range();
        double durationInSeconds = xRange.upper - xRange.lower;
        const double secondsInHour = 3600.0;

        if (durationInSeconds < secondsInHour) {
            timeTicker->setTimeFormat("%m:%s.%z");
            customPlot->xAxis->setLabel("Time (Min:S.MS)");
        } else {
            timeTicker->setTimeFormat("%h:%m:%s.%z");
            customPlot->xAxis->setLabel("Time (H:Min:S.MS)");
        }

        customPlot->yAxis->setLabel("y");

        customPlot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);
    }
}

void
MainWindow::_lineStyle(int index, int i, bool from){
    QCustomPlot* customPlot = MainWindow::getMainWindow()->ui().customPlot;
    QPen pen;

    if (from && !_conf_plot) {
        static QStringList predefinedColors = {"Red","Green","Blue","Magenta","LawnGreen","Pink","DeepSkyBlue","Orange","DarkCyan","Gold"};

        if (_color_idx >= 0 && _color_idx < predefinedColors.size()) {
            pen.setColor(QColor(predefinedColors[_color_idx]));
        } else {
            int  R = QRandomGenerator::global()->bounded(255);
            int  G = QRandomGenerator::global()->bounded(255);
            int  B = QRandomGenerator::global()->bounded(255);
            pen.setColor(QColor(R, G, B));
        }
        _replot = true;
    } else {
        if (i < 0 || i >= colors[0].size()) {
            i = 0;
        }
        pen.setColor(colors[0].at(i));
        _replot = false;
    }

    switch (index) {
    case 0: // Normal
        break;
    case 1: // Line1
        pen.setWidthF(2);
        break;
    case 2: // Line2
        customPlot->graph()->setBrush(QBrush(QColor(0, 0, 255, 20)));
        break;
    case 3: // Line3
        pen.setWidthF(2);
        customPlot->graph()->setBrush(QBrush(QColor(0, 0, 255, 20)));
        break;
    case 4: // Dot1
        pen.setStyle(Qt::DashLine);
        break;
    case 5: // Dot2
        pen.setStyle(Qt::DotLine);
        pen.setWidthF(2);
        break;
    case 6: // Dot3
        pen.setStyle(Qt::DashDotLine);
        customPlot->graph()->setBrush(QBrush(QColor(0, 255, 0, 20)));
        break;
    case 7: // Mark1
        pen.setWidthF(1);
        customPlot->graph()->setScatterStyle(QCPScatterStyle(shapes[0].at(0)));
        break;
    case 8: // Mark2
        pen.setWidthF(1);
        customPlot->graph()->setScatterStyle(QCPScatterStyle(shapes[0].at(1)));
        break;
    case 9: // Mark3
        customPlot->graph()->setLineStyle(QCPGraph::lsNone);
        customPlot->graph()->setScatterStyle(QCPScatterStyle(shapes[0].at(0)));
        break;
    default: // Normal
        break;
    }
    customPlot->graph()->setPen(pen);
}

bool
MainWindow::_findTable(QString table)
{
//    qCDebug(MAIN_WINDOW_LOG) << _groupName;
    if(_groupName.contains(table)){
//        qCDebug(MAIN_WINDOW_LOG) << "find table";
        return true;
    }

    qCDebug(MAIN_WINDOW_LOG) << "can not find table";
    return false;
}

bool
MainWindow::_findField(QString table, QString field)
{
    if (_is_constant) return true;

    int ItemCount = APLDataCache::get_singleton()->getItemCount(table);
    for (int j = 0; j < ItemCount; j++) {
        if (APLDataCache::get_singleton()->getItemName(table, j).compare(field) == 0) {
            return true;
        }
    }

    qCDebug(MAIN_WINDOW_LOG) << "can not find field" << table << field;
    return false;
}

void MainWindow::_confOpenedTrigger()
{
    QList<int> list;

    _ui.splitter->setSizes(list<<0<<1);
    _conf_plot = true;

    clear_alreadyPloted();

    plotConf(_conf);
}

void MainWindow::_onMouseMove(QMouseEvent *event)
{
    if (!_mIsTracerEnabled) {
        return;
    }

    QCustomPlot* customPlot = MainWindow::getMainWindow()->ui().customPlot;

    // 检查鼠标是否在图表区域内
    if (customPlot->axisRect()->rect().contains(event->pos()))
    {
        // 1. 将鼠标的像素位置转换为 x 轴的坐标值 (单位：秒)
        double x_coord = customPlot->xAxis->pixelToCoord(event->pos().x());

        // 2. 更新竖线位置（QCPItemStraightLine 为无限直线，用 (x,0)-(x,1) 始终贯通当前 Y 轴视口）
        _mTracerLine->point1->setCoords(x_coord, 0.0);
        _mTracerLine->point2->setCoords(x_coord, 1.0);
        _mTracerLine->setVisible(true);

        // 3. 按当前日志时间单位（TimeUS / TimeMS）换算原始时间值
        const double factor = (x_unit == 1) ? 1000.0 : 1000000.0;
        const QString unitStr = (x_unit == 1) ? QStringLiteral(" ms") : QStringLiteral(" us");
        double x_raw = x_coord * factor;

        // 4. 更新文本标签内容和位置（X 为数据坐标，Y 固定在图表顶部比例 0.04）
        _mTracerText->setText(QString::number(x_raw, 'f', 0) + unitStr);
        _mTracerText->position->setCoords(x_coord, 0.04);
        _mTracerText->setVisible(true);

        // 5. 重新绘制图表以显示更新
        customPlot->replot();
    }
    else
    {
        // 如果鼠标移出图表区域，则隐藏跟踪器
        if (_mTracerLine->visible() || _mTracerText->visible())
        {
            _mTracerLine->setVisible(false);
            _mTracerText->setVisible(false);
            customPlot->replot();
        }
    }
}

void MainWindow::_onMousePress(QMouseEvent *event)
{
    if (!_mIsTracerEnabled || event->button() != Qt::LeftButton) {
        return;
    }

    QCustomPlot* customPlot = MainWindow::getMainWindow()->ui().customPlot;

    if (customPlot->axisRect()->rect().contains(event->pos()))
    {
        const double factor = (x_unit == 1) ? 1000.0 : 1000000.0;
        const QString unitStr = (x_unit == 1) ? QStringLiteral(" ms") : QStringLiteral(" us");
        double x_coord = customPlot->xAxis->pixelToCoord(event->pos().x());
        double x_raw = x_coord * factor;
        quint64 x_raw_u64 = static_cast<quint64>(qMax<qint64>(0, qRound64(x_raw)));

        // 创建固定的竖线（无限直线，Y 轴缩放平移时始终贯通视口）
        QCPItemStraightLine* fixedLine = new QCPItemStraightLine(customPlot);
        fixedLine->point1->setCoords(x_coord, 0.0);
        fixedLine->point2->setCoords(x_coord, 1.0);
        fixedLine->setPen(QPen(Qt::red, 1, Qt::DashLine));

        // 固定文本标签：X 为绘图坐标，Y 为轴区比例 0.11（位于动态游标下方，不受负 Y 轴影响）
        QCPItemText* fixedText = new QCPItemText(customPlot);
        fixedText->setLayer("overlay");
        fixedText->position->setTypeX(QCPItemPosition::ptPlotCoords);
        fixedText->position->setTypeY(QCPItemPosition::ptAxisRectRatio);
        fixedText->position->setCoords(x_coord, 0.11);
        fixedText->setPositionAlignment(Qt::AlignTop | Qt::AlignHCenter);
        fixedText->setText(QString::number(x_raw_u64) + unitStr);
        fixedText->setFont(QFont("Arial", 10));
        fixedText->setColor(Qt::red);
        fixedText->setPadding(QMargins(5, 5, 5, 5));
        fixedText->setBrush(QBrush(QColor(255, 255, 255, 200)));

        _mFixedLines.append(fixedLine);
        _mFixedTexts.append(fixedText);
        _x_us.append(x_raw_u64);

        if (_mFixedLines.length() > 2) {
            customPlot->removeItem(_mFixedLines.front());
            customPlot->removeItem(_mFixedTexts.front());
            _mFixedLines.pop_front();
            _mFixedTexts.pop_front();
            _x_us.pop_front();
        }
        if (_mFixedLines.length() == 2) {
            quint8 minIdx = 0;
            quint8 maxIdx = 1;
            if (_x_us.first() > _x_us.last()) {
                minIdx = 1;
                maxIdx = 0;
            }
            _dialog->setTrimFrom(_x_us.at(minIdx));
            _dialog->setTrimTo(_x_us.at(maxIdx));

            // 两条标线齐备时，在第 2 条标线顺带显示时间差 Δt
            double dt_sec = static_cast<double>(_x_us.at(maxIdx) - _x_us.at(minIdx)) / factor;
            _mFixedTexts.first()->setText(QString::number(_x_us.first()) + unitStr);
            _mFixedTexts.last()->setText(QString("%1%2 (Δt: %3 s)")
                                             .arg(QString::number(_x_us.last()))
                                             .arg(unitStr)
                                             .arg(QString::number(dt_sec, 'f', 3)));
        }

        customPlot->replot();
    }
}

void MainWindow::clearFixedMarkers()
{
    QCustomPlot* customPlot = MainWindow::getMainWindow()->ui().customPlot;

    // 清除所有固定的线条
    for (QCPItemStraightLine* line : _mFixedLines) {
        customPlot->removeItem(line);
    }
    _mFixedLines.clear();

    // 清除所有固定的文本
    for (QCPItemText* text : _mFixedTexts) {
        customPlot->removeItem(text);
    }
    _mFixedTexts.clear();

    _x_us.clear();

    customPlot->replot();
}

void MainWindow::_onTracerToggled(bool checked)
{
    // 1. 更新我们的状态标志
    _mIsTracerEnabled = checked;

    // 2. 如果是取消勾选 (checked 为 false)，则立即隐藏跟踪器
    if (!checked) {
        clearFixedMarkers();
        if (_mTracerLine && _mTracerText) {
            _mTracerLine->setVisible(false);
            _mTracerText->setVisible(false);
            _ui.customPlot->replot();
        }
    }
}

/* 生成 Python 前从消息树收集数据：每个勾选了字段的消息表只收集一条，
 * 导出脚本中每个表只生成一次 getData/get_data 读取。
 * Split Table 分组时顶层是基名、实例号子节点下才是字段，
 * 真实表名 = 基名 + 实例号（如 BARO0），与导出的 DB 表/CSV 文件名保持一致 */
QList<QPair<QString, QStringList>> MainWindow::_genPyDataFields(void)
{
    QList<QPair<QString, QStringList>> dataFields;

    for (int i=0; i<_ui.treeWidget->topLevelItemCount(); ++i) {
        QTreeWidgetItem* tableItem = _ui.treeWidget->topLevelItem(i);

        if (tableItem->childCount() > 0 && tableItem->child(0)->childCount() > 0) {
            /* 分组结构：遍历实例号节点 */
            for (int j=0; j<tableItem->childCount(); ++j) {
                QTreeWidgetItem* instanceItem = tableItem->child(j);
                QString tableName = tableItem->text(0) + instanceItem->text(0);

                int selectedCount = 0;
                QStringList fields;
                for (int k=0; k<instanceItem->childCount(); ++k) {
                    fields.append(instanceItem->child(k)->text(0));
                    if (instanceItem->child(k)->checkState(0) == Qt::Checked) {
                        selectedCount++;
                    }
                }

                if (selectedCount == 0) continue;
                if (!APLDataCache::get_singleton()->isEmpty(tableName) || _dialog->get_csv_mode()) {
                    dataFields.append(qMakePair(tableName, fields));
                }
            }
            continue;
        }

        int selectedCount = 0;
        QStringList fields;
        for (int j=0; j<tableItem->childCount(); ++j) {
            fields.append(tableItem->child(j)->text(0));
            if (tableItem->child(j)->checkState(0) == Qt::Checked) {
                selectedCount++;
            }
        }

        if (selectedCount == 0) continue;
        if (!APLDataCache::get_singleton()->isEmpty(tableItem->text(0)) || _dialog->get_csv_mode()) {
            dataFields.append(qMakePair(tableItem->text(0), fields));
        }
    }

    return dataFields;
}

void MainWindow::_generatePyDB(bool checked)
{
    Q_UNUSED(checked);
    QString db_name = _dialog->get_db_name();
    if (db_name.length() == 0) {
        QFileInfo fileInfo(_dialog->get_logdir());
        QString baseName = fileInfo.completeBaseName();
        QString dirPath = fileInfo.absolutePath();
        QString newExtension = "db";
        db_name = QDir(dirPath).filePath(baseName + "." + newExtension);
    }

    QString path = APLRead::getAPLRead()->getFilePath();

    if (MainWindow::getMainWindow()->dialog()->get_csv_mode()) {
        path = MainWindow::getMainWindow()->dialog()->get_logdir();
        QDir currentDir(path);
        if (currentDir.cdUp() && currentDir.cdUp()) { // 切换到上 2 级目录
            path = _dialog_python->ensurePyToolDir(currentDir.absolutePath());
        }
    } else if (!path.isEmpty()) {
        path = _dialog_python->ensurePyToolDir(path);
    }
    _genPyDB->clear();
    /* clear() 会把 m_databaseName 一并清空（f2a58c1 把 clear 挪到了生成之前），
     * db 名必须在 clear 之后再设置，否则脚本里嵌入的默认 db_name 是空串 */
    _genPyDB->setDatabaseName(db_name);
    const QList<QPair<QString, QStringList>> dataFields = _genPyDataFields();
    for (const auto& dataField : dataFields) {
        _genPyDB->addDataField(dataField.first, dataField.second);
    }
    _genPyDB->exportToPython(path + "/generated_for_db.py");
    clearGraph();

    _dialog->ignore_db(false);
    setIgnoreDBChecked(_dialog->get_python_ingnore_db());
}

void MainWindow::_generatePyCSV(bool checked)
{
    Q_UNUSED(checked);
    QString db_name = APLDataCache::get_singleton()->get_export_dir();
    if (db_name.length() == 0 || _dialog->get_csv_mode()) {
        QFileInfo fileInfo(_dialog->get_logdir());
        QString dirPath = fileInfo.absolutePath();
        db_name = dirPath;
    }

    QString path = APLRead::getAPLRead()->getFilePath();

    if (MainWindow::getMainWindow()->dialog()->get_csv_mode()) {
        path = MainWindow::getMainWindow()->dialog()->get_logdir();
        QDir currentDir(path);
        if (currentDir.cdUp() && currentDir.cdUp()) { // 切换到上 2 级目录
            path = _dialog_python->ensurePyToolDir(currentDir.absolutePath());
        }
    } else if (!path.isEmpty()) {
        path = _dialog_python->ensurePyToolDir(path);
    }
    _genPyCSV->clear();
    /* 与 _generatePyDB 同理：clear() 会清掉文件夹名，必须在 clear 之后再设置 */
    _genPyCSV->setLogFolderName(db_name);
    const QList<QPair<QString, QStringList>> dataFields = _genPyDataFields();
    for (const auto& dataField : dataFields) {
        _genPyCSV->addDataField(dataField.first, dataField.second);
    }
    _genPyCSV->exportToPython(path + "/generated_for_csv.py");
    clearGraph();

    _dialog->ignore_db(true);
    setIgnoreDBChecked(_dialog->get_python_ingnore_db());
}

void
MainWindow::plotConf(QStringList conf)
{
    clearGraphNotTree();
    _plotConf = true;

    static const QRegularExpression reg_1("^[A-Za-z0-9_]+\\.[A-Za-z0-9_]+\\.\\d\\.\\d$");
    static const QRegularExpression reg_2("^[A-Za-z0-9_]+\\.[A-Za-z0-9_]+\\.\\d\\.\\d\\(\\s*\\-?\\d+\\.?\\d*(?:[eE][+-]?\\d+)?\\s*,\\s*\\-?\\d+\\.?\\d*(?:[eE][+-]?\\d+)?\\s*,\\s*\\-?\\d+\\.?\\d*(?:[eE][+-]?\\d+)?\\s*\\)$");
    static const QRegularExpression reg_3("^\\<\\s*[A-Za-z0-9_]*\\s*\\>\\s*[A-Za-z0-9_]+\\:\\-?\\d+\\.?\\d*(?:[eE][+-]?\\d+)?\\s+\\d\\.\\d$");

    for (int i = 0; i < conf.length(); i++) {
        // 每行独立初始化，防止上一行的 scale/offset/table/field 串味到下一行
        QString table;
        QString field;
        QString style("0");
        QString color("0");
        QString scale("1");
        QString offsetX("0");
        QString offsetY("0");
        bool check_ok = false;

        QString str = conf.at(i).trimmed();
        if (str.isEmpty()) {
            continue;
        }

        if (reg_1.match(str).hasMatch()) {
            QStringList list = str.split(".");
            table = list[0];
            field = list[1];
            style = list[2];
            color = list[3];
            check_ok = true;
        } else if (reg_2.match(str).hasMatch()) {
            QString table_filed_style_color(str.left(str.indexOf("(")));
            QStringList list_1 = table_filed_style_color.split(".");
            table = list_1[0];
            field = list_1[1];
            style = list_1[2];
            color = list_1[3];

            QString scale_offsetX_offsetY(str.mid(str.indexOf("(") + 1, str.indexOf(")") - str.indexOf("(") - 1).remove(QRegularExpression("\\s")));
            QStringList list = scale_offsetX_offsetY.split(",");
            scale   = list[0];
            offsetX = list[1];
            offsetY = list[2];
            check_ok = true;
        } else if (reg_3.match(str).hasMatch()) {
            QString command_str(str.simplified());
            QString command = command_str.mid(command_str.indexOf("<") + 1, command_str.indexOf(">") - command_str.indexOf("<") - 1).trimmed();
            if (command.compare("const") == 0 || command.isEmpty()) {
                QString afterCmd = command_str.mid(command_str.indexOf(">") + 1).trimmed();
                QStringList list = afterCmd.split(QRegularExpression("[:\\s]+"), Qt::SkipEmptyParts);
                if (list.size() >= 3) {
                    table = list[0];
                    field = x_unit == 1 ? QString("TimeMS") : QString("TimeUS");
                    QString constant_value = list[1];
                    QStringList style_color_list = list[2].split(".");
                    if (style_color_list.size() >= 2) {
                        style = style_color_list[0];
                        color = style_color_list[1];
                        _constant_value = constant_value.toDouble();
                        _is_constant = true;
                        check_ok = true;
                    }
                }
            }
        } else {
            qCDebug(MAIN_WINDOW_LOG) << "Invalid conf line:" << str;
        }

        if (!check_ok) {
            _is_constant = false;
            continue;
        }

        if (_findTable(table) || _dialog->get_csv_mode()) {
            if (_findField(table, field) || _dialog->get_csv_mode()) {
                plotGraph(table,
                          field,
                          offsetX.toInt(),
                          offsetY.toDouble(),
                          scale.toDouble(),
                          style.toInt(),
                          color.toInt(),
                          0,
                          true);
            } else {
                _is_constant = false;
            }
        } else {
            _is_constant = false;
        }
    }
    _ui.customPlot->replot();

    _conf_plot = false;
}
