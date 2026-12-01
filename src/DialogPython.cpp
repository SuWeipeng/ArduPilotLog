#include "DialogPython.h"
#include "APLReadConf.h"
#include "APLDataCache.h"
#include "mainwindow.h"
#include "APLRead.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QProcess>
#include <QSharedPointer>

APL_LOGGING_CATEGORY(DIALOGPYTHON_LOG,        "DialogPythonLog")

DialogPython::DialogPython(QWidget *parent)
    : QDialog(parent)
    , _aplReadConf(new APLReadConf)
    , _qfileDialogLoad(new QFileDialog)
{
    connect(_qfileDialogLoad,  &QFileDialog::fileSelected, _aplReadConf, &APLReadConf::getFileDir);
}

DialogPython::~DialogPython()
{
    delete _aplReadConf;
    delete _qfileDialogLoad;
}

bool DialogPython::isDirExist(QString fullPath)
{
    QDir dir(fullPath);

    if(dir.exists())
    {
        return true;
    }
    return false;
}

QString DialogPython::ensurePyToolDir(const QString& basePath)
{
    if (basePath.isEmpty()) {
        return QString();
    }

    QString pythonDir = QString("%1/PyTool").arg(basePath);
    QString utilitiesDir = QString("%1/utilities").arg(pythonDir);

    if (!isDirExist(pythonDir)) {
        QDir().mkpath(pythonDir);
    }
    if (!isDirExist(utilitiesDir)) {
        QDir().mkpath(utilitiesDir);
    }

    auto writeIfMissing = [](const QString& filePath, const QByteArray& content) {
        if (!QFile::exists(filePath)) {
            QFile f(filePath);
            if (f.open(QIODevice::WriteOnly | QIODevice::Text)) {
                f.write(content);
                f.close();
            }
        }
    };

    writeIfMissing(QString("%1/QuadPlane_example_01_DB.py").arg(pythonDir), example_01.toUtf8());
    writeIfMissing(QString("%1/QuadPlane_example_02_DB.py").arg(pythonDir),
                   (example_02_1_of_3 + example_02_2_of_3 + example_02_3_of_3).toUtf8());
    writeIfMissing(QString("%1/example_log_download.txt").arg(pythonDir),
                   QString("https://drive.google.com/drive/folders/1YHfcqXl9vxriioPVBlYudXmWCDvZKrsK?usp=sharing").toUtf8());
    writeIfMissing(QString("%1/QuadPlane_example_01_CSV.py").arg(pythonDir), example_03.toUtf8());

    writeIfMissing(QString("%1/LogDBParser.py").arg(utilitiesDir), lib_01.toUtf8());
    writeIfMissing(QString("%1/MathCommon.py").arg(utilitiesDir), lib_02.toUtf8());
    writeIfMissing(QString("%1/utilities.py").arg(utilitiesDir), lib_03.toUtf8());
    writeIfMissing(QString("%1/LogCSVParser.py").arg(utilitiesDir), lib_04.toUtf8());

    return pythonDir;
}

void DialogPython::showFile()
{
    QString path = APLRead::getAPLRead()->getFilePath();

    if (MainWindow::getMainWindow()->dialog()->get_csv_mode()) {
        path = MainWindow::getMainWindow()->dialog()->get_logdir();
        QDir currentDir(path);
        if (currentDir.cdUp() && currentDir.cdUp()) { // 切换到上 2 级目录
            QString parentPath = currentDir.absolutePath();
            QString confPath = QString("%1/PyTool").arg(parentPath);
            if (isDirExist(confPath)) {
                path = confPath;
            } else {
                path = ensurePyToolDir(parentPath);
            }
        }
    } else if (!path.isEmpty()) {
        path = ensurePyToolDir(path);
    }

    QString scriptFile = _qfileDialogLoad->getOpenFileName(this
                                                           ,"open plot config"
                                                           ,path
                                                           ,"Config files(*.py)");
    if (scriptFile.isEmpty()) {
        return;
    }

    QFileInfo fileInfo(scriptFile);
    QString suffix = fileInfo.suffix();
    if (suffix.compare("py", Qt::CaseInsensitive) == 0) {
        QString pythonPath = MainWindow::getMainWindow()->dialog()->get_python_path();
        if (pythonPath.isEmpty()) {
            QMessageBox::warning(this, tr("Python Path Not Configured"),
                                 tr("Invalid or empty \"python_path\" in settings.json.\n"
                                    "Please configure a valid Python executable path and try again."));
            return;
        }

        QString scriptPath = scriptFile;

        QString db_name = MainWindow::getMainWindow()->dialog()->get_db_name();
        if (db_name.length() == 0 && !MainWindow::getMainWindow()->dialog()->get_python_ingnore_db()) {
            QFileInfo logInfo(MainWindow::getMainWindow()->dialog()->get_logdir());
            QString baseName = logInfo.completeBaseName();
            QString dirPath = logInfo.absolutePath();
            db_name = QDir(dirPath).filePath(baseName + ".db");
        }

        QFile dbFile(db_name);
        QDir dir;
        if (!dbFile.exists() || MainWindow::getMainWindow()->dialog()->get_python_ingnore_db()) {
            if (!MainWindow::getMainWindow()->dialog()->get_python_ingnore_db()) {
                qCDebug(DIALOGPYTHON_LOG) << QString("%1 does NOT exist! Checking CSV folder...").arg(db_name);
            }
            db_name = APLDataCache::get_singleton()->get_export_dir();
            if (db_name.length() == 0) {
                QFileInfo logInfo(MainWindow::getMainWindow()->dialog()->get_logdir());
                QString baseName = logInfo.completeBaseName();
                QString dirPath = logInfo.absolutePath();
                db_name = QDir(dirPath).filePath(baseName + "_csv");
                if (MainWindow::getMainWindow()->dialog()->get_csv_mode()){
                    db_name = dirPath;
                }
            }
            if (!dir.exists(db_name)) {
                QMessageBox::information(this, tr("Information"),
                                         QString("%1 does NOT exist! Please 'Export *.db' or 'Export *.csv' first.").arg(db_name));
                return;
            }
        }

        QProcess *process = new QProcess(this);
        process->setWorkingDirectory(fileInfo.absolutePath());
        process->setProcessChannelMode(QProcess::SeparateChannels);

        auto stderrBuffer = QSharedPointer<QString>::create();

        // 实时输出标准输出
        connect(process, &QProcess::readyReadStandardOutput,
                this, [this, process]() {
                    QByteArray data = process->readAllStandardOutput();
                    if (!data.isEmpty()) {
                        QString message(QString::fromUtf8(data));
                        if (message.contains("Error:")) {
                            QMessageBox::information(this, tr("Information"), message);
                        }
                        qCDebug(DIALOGPYTHON_LOG) << "Output:" << message;
                    }
                });

        // 实时输出标准错误并缓存用于退出报错提示
        connect(process, &QProcess::readyReadStandardError,
                this, [process, stderrBuffer]() {
                    QByteArray data = process->readAllStandardError();
                    if (!data.isEmpty()) {
                        QString errText = QString::fromUtf8(data);
                        stderrBuffer->append(errText);
                        qCDebug(DIALOGPYTHON_LOG) << "Error:" << errText;
                    }
                });

        // 进程结束时的清理与错误反馈
        connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
                this, [this, process, stderrBuffer](int exitCode, QProcess::ExitStatus exitStatus) {
                    qCDebug(DIALOGPYTHON_LOG) << "Process finished with exit code:" << exitCode;

                    QByteArray remainingOutput = process->readAllStandardOutput();
                    QByteArray remainingError = process->readAllStandardError();

                    if (!remainingOutput.isEmpty()) {
                        qCDebug(DIALOGPYTHON_LOG) << "Final Output:" << QString::fromUtf8(remainingOutput);
                    }
                    if (!remainingError.isEmpty()) {
                        QString errText = QString::fromUtf8(remainingError);
                        stderrBuffer->append(errText);
                        qCDebug(DIALOGPYTHON_LOG) << "Final Error:" << errText;
                    }

                    if ((exitCode != 0 || exitStatus != QProcess::NormalExit) && !stderrBuffer->trimmed().isEmpty()) {
                        QMessageBox::warning(this, tr("Python Script Error"),
                                             tr("Script exited with code %1:\n\n%2")
                                                 .arg(exitCode)
                                                 .arg(stderrBuffer->trimmed().left(1500)));
                    }

                    process->deleteLater();
                });

        // 进程启动错误处理
        connect(process, &QProcess::errorOccurred,
                this, [this, process](QProcess::ProcessError error) {
                    qCDebug(DIALOGPYTHON_LOG) << "Process error:" << error;
                    if (error == QProcess::FailedToStart) {
                        QMessageBox::warning(this, tr("Python Process Error"),
                                             tr("Failed to start Python process. Please verify python_path in settings.json."));
                    }
                    process->deleteLater();
                });

        process->start(pythonPath, QStringList() << "-u" << scriptPath << db_name);
    }
}
