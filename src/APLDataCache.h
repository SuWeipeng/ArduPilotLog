#ifndef APLDATACACHE_H
#define APLDATACACHE_H

#include <QObject>
#include <QMap>
#include <QString>
#include <QStringList>
#include <QVector>
#include <QJsonObject>
#include <QReadWriteLock>
#include "APLLoggingCategory.h"

Q_DECLARE_LOGGING_CATEGORY(APLDATACACHE_LOG)

// 存储一种消息（如 "ATT"）的所有列数据
struct MessageData
{
    quint8 type;
    QString format;
    QStringList headers;            // 列名: "TimeUS", "Roll", "Pitch"
    QVector<QVector<double>> columns; // 列数据
    QString labels;
};

class APLDataCache : public QObject
{
    Q_OBJECT
public:
    static APLDataCache* get_singleton() {
        return _singleton;
    }

    explicit APLDataCache(QObject *parent = nullptr);

    // 添加一个新的消息格式定义
    void addFormat(const quint8 &type, const QString &name, const QString &format, const QString &labels, const qint16 &i=-1);

    // 添加一行解码后的数据（字符串形式）
    void addData(const QString &name, const QString &new_name, const uchar *payload, const qint16 &i, const int &payload_len);

    // 获取绘图所需的数据列
    QVector<double> getColumn(const QString &messageName, const QString &columnName);

    // 将缓存的数据写入文件
    void exportToFile(const QString &outputDir);

    int getTableNum();
    int getGroupCount();
    QString getGroupName(int i);
    QString getTableName(int i);
    QString getItemName(QString table, int i);
    int getItemCount(QString table);
    bool getData(QString table, QString field, int len, QVector<double>& data, double offset = 0, double scale = 1);
    int getLen(QString table, QString field);
    void getFormat(quint8 &id, QString &name, QString &format);
    bool checkMainTable(quint8 id); //true: id already exist
    const QMap<QString, MessageData>& getStore() const { return _store; }
    const QMap<QString, QList<QByteArray>>& getBinaryStore() const { return _binary_store; }
    QMap<QString, MessageData> snapshotStore() const { QReadLocker locker(&_lock); return _store; }
    QMap<QString, QList<QByteArray>> snapshotBinaryStore() const { QReadLocker locker(&_lock); return _binary_store; }
    QVector<QVariant> parseBinaryData(const QByteArray& data, const QByteArray& format) const;
    QString getTableFormat(const QString& table) const;
    QStringList getTableHeaders(const QString& table) const;
    int getRowCount(const QString& table) const;
    QList<QVector<QVariant>> getParsedRows(const QString& table, int offset = 0, int limit = -1) const;
    void reset();
    bool isEmpty(const QString& tableName) const { QReadLocker locker(&_lock); return !_binary_store.contains(tableName); }
    // 返回拆分表（如 "BARO0"）的基名（"BARO"）；只信任拆分时的精确记录，
    // 非拆分产生的表名（含原名恰好带数字的，如 "ES1"）一律返回空串
    QString splitBaseName(const QString& tableName) const;

    void setTableSplit(bool enabled);
    void setSaveCSV(bool enabled);
    void setTrimFrom(quint64 v);
    void setTrimTo(quint64 v);
    void setFilterMode(const qint8& v);
    void setFilterInclude(const QStringList& v);
    void setFilterExclude(const QStringList& v);
    void setFilterFile(const QString& v);

    QString get_export_dir() const { QReadLocker locker(&_lock); return _export_dir; }

    bool trim_complete = false;
    bool export_csv    = false;

signals:
    void csvExported();

private:
    static APLDataCache* _singleton;
    mutable QReadWriteLock _lock{QReadWriteLock::Recursive};

    QMap<QString, MessageData> _store;     // 内存存储核心
    QMap<QString, MessageData> _instantiable_store;
    QMap<QString, QList<QByteArray>> _binary_store; // 新增的二进制数据仓库
    QMap<QString, QString>     _split_base_of;   // 拆分产生的表名 → 基名（如 "BARO0" → "BARO"）
    QJsonObject                _metadata;  // 用于生成 metadata.json
    QStringList                _maintable_ids;
    QStringList                _maintable_names;
    QStringList                _maintable_formats;
    bool                       _table_split = false;
    bool                       _save_csv = false;
    quint64                    _trim_from = 0;
    quint64                    _trim_to = 0;
    qint8                      _filter_mode = -1;
    QStringList                _filter_include;
    QStringList                _filter_exclude;
    QString                    _filter_file;
    QString                    _export_dir;

    bool    _shouldKeepRow(const QString& tableName, const QString& format, const uchar* payload, int payload_len);
    QString _sanitizeCSVFieldName(const QString& fieldName) const;
};

#endif // APLDATACACHE_H
