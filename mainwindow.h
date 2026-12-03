#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMap>
#include <QPair>
#include <QDir>
#include <QStringList>
#include <QSqlDatabase>
#include <QSystemTrayIcon>
#include "ui_mainwindow.h"

#include "APLLoggingCategory.h"
#include "APLDockWidget.h"
#include "src/Dialog.h"
#include "src/DialogLoad.h"
#include "src/DialogPython.h"
#include "src/PythonExporter.h"
#include "src/PythonExporterCSV.h"
#include "qcustomplot.h"

Q_DECLARE_LOGGING_CATEGORY(MAIN_WINDOW_LOG)

class QCheckBox;
class APLMcpServer;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0, bool startInTray = false);
    ~MainWindow();

    static bool        get_X_axis_changed()       { return _X_axis_changed; }
    static void        set_X_axis_changed(bool b) { _X_axis_changed = b; }
    static MainWindow* getMainWindow()            { return _instance; }
    Ui::MainWindow&    ui()                       { return _ui; }
    QSqlDatabase&      db()                       { return _apldb; }
    Dialog*        dialog()                       { return _dialog; }
    void        requestTableList();
    void        closeEvent(QCloseEvent * event);

    void initTreeWidget();
    void clearLoadedTables();
    bool isTopItem(QTreeWidgetItem* item);
    QStringList getFieldList(const QString& table);
    void setChildCheckState(QTreeWidgetItem *item, Qt::CheckState cs, int column);
    void setParentCheckState(QTreeWidgetItem *item, int column);
    void set_conf(QStringList conf) { _conf = conf; }
    const QList<quint64>& get_x_us(void) { return _x_us; }
    void setSplitActionVisible(bool visible);
    void setIgnoreDBChecked(bool checked);
    void setSplitCheckedWithoutReopen(bool checked);
    void setSuppressSavePopup(bool suppress) { _suppressSavePopup = suppress; }
    bool plotSeriesFromMcp(const QString& table,
                           const QString& field,
                           int offsetX,
                           double offsetY,
                           double scale,
                           int lineStyle,
                           int colorIdx);
    bool loadConfFile(const QString& confPath, QString* errOut = nullptr);
    void setViewTimeRange(double startSec, double endSec, bool rescaleY = true);
    QByteArray capturePlotPng(int width = 1280, int height = 720);
    APLMcpServer* mcpServer() const { return _mcpServer; }
    void requestForceQuit();

    QVector<QCPScatterStyle::ScatterShape> shapes[10];
    QVector<QColor>                        colors[10];
    bool isDirExist(QString fullPath)
    {
        QDir dir(fullPath);

        if(dir.exists())
        {
            return true;
        }
        return false;
    }

    uint8_t x_unit; // 0-us, 1-ms

public slots:
    void itemChangedSlot(QTreeWidgetItem* item, int column);
    void plotGraph(QString tables,
                   QString fields,
                   int     offsetX,
                   double  offsetY,
                   double  scale,
                   int     linestyle,
                   int     color,
                   bool    visible,
                   bool    from);    // false:DataAnalyzeController,true:Other
    void clear_alreadyPloted() { _alreadyPloted.clear(); _color_idx = -1; }
    void clearGraph();
    void clearGraphNotTree();
    void clearFixedMarkers();
    void plotConf(QStringList conf);

private slots:
    void _showDockWidgetAction(bool show);
    void _plotGraph(QTreeWidgetItem *item, int column);
    void _removeGraph(QTreeWidgetItem *item, int column);
    void _resetGraph();
    void _zoomX();
    void _zoomY();
    void _zoomAll();
    void on_customPlot_customContextMenuRequested();
    void _saveSuccessMessage();
    void _confOpenedTrigger();
    void _onMouseMove(QMouseEvent *event);
    void _onMousePress(QMouseEvent *event);
    void _onTracerToggled(bool checked);
    void _onMinimizeToTrayToggled(bool checked);
    void _onMcpToggled(bool checked);
    void _onTrayActivated(QSystemTrayIcon::ActivationReason reason);
    void _toggleWindowVisibility();
    void _copyMcpHttpConfig();
    void _copyMcpStdioConfig();
    void _generatePyDB(bool checked);
    void _generatePyCSV(bool checked);

signals:
    void treeWidgetAddItem(QString name);
    void tableListReady();
    void dataReady(QMap<QString, QStringList> data);

private:
    Ui::MainWindow      _ui;
    Dialog*             _dialog;
    DialogLoad*         _dialog_load;
    DialogPython*       _dialog_python;
    QCPItemStraightLine* _mTracerLine;
    QCPItemText*        _mTracerText;
    PythonExporter*     _genPyDB;
    PythonExporterCSV*  _genPyCSV;
    bool                _mIsTracerEnabled;
    QList<QCPItemStraightLine*> _mFixedLines;
    QList<QCPItemText*> _mFixedTexts;
    QList<quint64>      _x_us;
    static bool         _customPlot_hold_on;
    static bool         _X_axis_changed;
    static MainWindow*  _instance;
    QString             _table;
    QString             _field;
    QStringList         _alreadyPloted;
    QStringList         _groupName;
    QStringList         _conf;
    bool                _conf_plot;
    bool                _is_constant;
    bool                _replot;
    bool                _plotConf;
    double              _constant_value;
    int                 _action_bold;
    QSqlDatabase        _apldb;
    qint8               _color_idx;

    QMap<QString, APLDockWidget*>   _mapName2DockWidget;
    QMap<QString, QAction*>         _mapName2Action;
    QAction*                        _splitAction;
    QCheckBox*                      _ignoreDBCheckBox;
    QAction*                        _minimizeToTrayAction;
    QAction*                        _mcpEnabledAction;
    QAction*                        _trayMcpAction;
    QSystemTrayIcon*                _trayIcon;
    QMenu*                          _trayMenu;
    APLMcpServer*                   _mcpServer;
    bool                            _minimizeToTray;
    bool                            _trayHintShown;
    bool                            _forceQuit;
    bool                            _suppressSavePopup;

    void _setupSystemTray(void);
    void _updateMcpUiState(void);
    void _buildCommonWidgets(void);
    void _showDockWidget(const QString &name, bool show);
    bool _createInnerDockWidget(const QString& widgetName);
    void _fileOpenedTrigger();
    void _clearTreeWidget(QTreeWidget *treeWidget);
    QList<QPair<QString, QStringList>> _genPyDataFields(void);
    void _lineStyle(int index, int i, bool from);
    bool _findTable(QString table);
    bool _findField(QString table, QString field);
    void _processData(double& data, double offset = 0, double scale = 1) { data = (data + offset) * scale; }
};

#endif // MAINWINDOW_H
