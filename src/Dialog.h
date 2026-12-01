#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QThread>
#include <QFile>
#include "APLLoggingCategory.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <QVariantMap>

Q_DECLARE_LOGGING_CATEGORY(DIALOG_LOG)

class APLRead;
class QFileDialog;

class SaveAsWorker : public QObject
{
  Q_OBJECT
public:
    explicit SaveAsWorker(QObject *parent = nullptr);
    ~SaveAsWorker();

private:

signals:
    void saveAsDone();
    void send_process(qint64 pos, qint64 size);

public slots:
    void run(const QString &dbdir);
};

class Dialog : public QDialog
{
    Q_OBJECT

    friend class APLDataCache;
    friend class MainWindow;
public:
    Dialog(QWidget *parent = 0);
    ~Dialog();

    APLRead* getAPLRead() const { return _aplRead; }
    QString  get_db_name() const { return _db_name; }
    QString  get_python_path() const { return _python_path; }
    QString  get_logdir() const { return _logdir; }
    bool     get_python_ingnore_db() const { return _python_ingnore_db; }
    bool     get_csv_mode() const { return _csv_mode; }
    bool     get_table_split() const { return _table_split; }
    quint64  get_trim_from() const { return _trim_from; }
    quint64  get_trim_to() const { return _trim_to; }
    bool     get_minimize_to_tray() const { return _minimize_to_tray; }
    bool     get_mcp_enabled() const { return _mcp_enabled; }
    int      get_mcp_port() const { return _mcp_port; }
    QStringList got_csvFileNames() const { return _csvFilesMap.keys(); }
    QStringList got_csvFieldNames(const QString& fileName) const { return _csvFilesMap.value(fileName); }
    QStringList got_csvFieldData(const QString& fileName, const QString& fieldName) const;
    QMap<QString, QStringList> got_csvMultipleFieldData(const QString& fileName, const QStringList& fieldNames) const;
    bool isDirExist(QString fullPath);
    void setTrimFrom(const quint64& v) { _trim_from = v; }
    void setTrimTo(const quint64& v) { _trim_to = v; }
    QString defaultDbExportPath() const;
    bool openLogFile(const QString& filePath, QString* errOut = nullptr);
    bool exportDbToPath(const QString& dbPath, QString* errOut = nullptr);
    bool exportCsvNow(QString* errOut = nullptr);
    bool trimRange(quint64 from, quint64 to, QString* errOut = nullptr);

public slots:
    void showFile();
    void saveFile();
    void saveAsDone();
    void onCsvExported();
    void trim();
    void split(bool checked);
    void ignore_db(bool checked);
    void setMinimizeToTray(bool enabled);
    void setMcpEnabled(bool enabled);

signals:
    void saveSuccess();
    void saveAsStart(const QString &dbdir);
    void settingsLoaded(const QJsonObject &settings);
    void gotCSVDir();

private:
    void loadSettings();
    void _updateSettingsJson(const QVariantMap &updates);

    APLRead     * _aplRead;
    QFileDialog * _qfiledialog;
    QThread     * _workThread;
    SaveAsWorker* _worker;
    QString       _opendir;
    QString       _filter_file;
    qint8         _filter_mode = -1;
    QStringList   _filter_include;
    QStringList   _filter_exclude;
    bool          _table_split = false;
    quint64       _trim_from = 0;
    quint64       _trim_to = 0;
    QString       _logdir;
    QString       _db_name;
    QString       _python_path;
    bool          _python_ingnore_db = false;
    bool          _csv_mode = false;
    bool          _minimize_to_tray = false;
    bool          _mcp_enabled = false;
    int           _mcp_port = 28765;
    QMap<QString, QStringList> _csvFilesMap;
};

#endif // DIALOG_H
