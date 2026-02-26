#pragma once

#include <QString>
#include <QVector>
#include <QDateTime>
#include <QObject>
#include <sqlite3.h>

struct KeyboardLog {
    int id;
    QString keyName;
    QDateTime timestamp;
    QString description;
};

class DatabaseManager : public QObject {
    Q_OBJECT

public:
    explicit DatabaseManager(QObject *parent = nullptr);
    ~DatabaseManager();

    // Initialize database
    bool initialize(const QString &dbPath = "auv_logs.db");
    
    // Log operations
    bool addLog(const QString &keyName, const QString &description = "");
    QVector<KeyboardLog> getLogs(int limit = 100);
    QVector<KeyboardLog> getLogsByKey(const QString &keyName);
    bool deleteLog(int id);
    bool clearAllLogs();
    int getTotalLogCount();
    
    // Get logs in JSON format for REST API
    QString getLogsAsJSON(int limit = 100);
    QString getLogsByKeyAsJSON(const QString &keyName);

private:
    sqlite3 *m_db;
    bool createTables();
    QString serializeLog(const KeyboardLog &log);
};
