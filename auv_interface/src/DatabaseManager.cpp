#include "DatabaseManager.h"
#include <QDebug>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>

DatabaseManager::DatabaseManager(QObject *parent) 
    : QObject(parent), m_db(nullptr) {
}

DatabaseManager::~DatabaseManager() {
    if (m_db) {
        sqlite3_close(m_db);
    }
}

bool DatabaseManager::initialize(const QString &dbPath) {
    int rc = sqlite3_open(dbPath.toStdString().c_str(), &m_db);
    
    if (rc != SQLITE_OK) {
        qWarning() << "Failed to open database:" << sqlite3_errmsg(m_db);
        return false;
    }
    
    qDebug() << "Database opened successfully at:" << dbPath;
    return createTables();
}

bool DatabaseManager::createTables() {
    const char *sql = R"(
        CREATE TABLE IF NOT EXISTS keyboard_logs (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            key_name TEXT NOT NULL,
            timestamp DATETIME DEFAULT CURRENT_TIMESTAMP,
            description TEXT
        );
        CREATE INDEX IF NOT EXISTS idx_key_name ON keyboard_logs(key_name);
        CREATE INDEX IF NOT EXISTS idx_timestamp ON keyboard_logs(timestamp);
    )";
    
    char *errMsg = nullptr;
    int rc = sqlite3_exec(m_db, sql, nullptr, nullptr, &errMsg);
    
    if (rc != SQLITE_OK) {
        qWarning() << "SQL error:" << errMsg;
        sqlite3_free(errMsg);
        return false;
    }
    
    qDebug() << "Database tables created successfully";
    return true;
}

bool DatabaseManager::addLog(const QString &keyName, const QString &description) {
    const char *sql = "INSERT INTO keyboard_logs(key_name, description) VALUES(?, ?);";
    sqlite3_stmt *stmt;
    
    int rc = sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        qWarning() << "Failed to prepare statement:" << sqlite3_errmsg(m_db);
        return false;
    }
    
    sqlite3_bind_text(stmt, 1, keyName.toStdString().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, description.toStdString().c_str(), -1, SQLITE_TRANSIENT);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    if (rc != SQLITE_DONE) {
        qWarning() << "Failed to insert log:" << sqlite3_errmsg(m_db);
        return false;
    }
    
    return true;
}

QVector<KeyboardLog> DatabaseManager::getLogs(int limit) {
    QVector<KeyboardLog> logs;
    const char *sql = "SELECT id, key_name, timestamp, description FROM keyboard_logs ORDER BY timestamp DESC LIMIT ?;";
    sqlite3_stmt *stmt;
    
    int rc = sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        qWarning() << "Failed to prepare statement:" << sqlite3_errmsg(m_db);
        return logs;
    }
    
    sqlite3_bind_int(stmt, 1, limit);
    
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        KeyboardLog log;
        log.id = sqlite3_column_int(stmt, 0);
        log.keyName = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
        log.timestamp = QDateTime::fromString(
            QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2))),
            "yyyy-MM-dd hh:mm:ss"
        );
        log.description = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
        logs.append(log);
    }
    
    sqlite3_finalize(stmt);
    return logs;
}

QVector<KeyboardLog> DatabaseManager::getLogsByKey(const QString &keyName) {
    QVector<KeyboardLog> logs;
    const char *sql = "SELECT id, key_name, timestamp, description FROM keyboard_logs WHERE key_name = ? ORDER BY timestamp DESC;";
    sqlite3_stmt *stmt;
    
    int rc = sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        qWarning() << "Failed to prepare statement:" << sqlite3_errmsg(m_db);
        return logs;
    }
    
    sqlite3_bind_text(stmt, 1, keyName.toStdString().c_str(), -1, SQLITE_TRANSIENT);
    
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        KeyboardLog log;
        log.id = sqlite3_column_int(stmt, 0);
        log.keyName = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
        log.timestamp = QDateTime::fromString(
            QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2))),
            "yyyy-MM-dd hh:mm:ss"
        );
        log.description = QString::fromUtf8(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
        logs.append(log);
    }
    
    sqlite3_finalize(stmt);
    return logs;
}

bool DatabaseManager::deleteLog(int id) {
    const char *sql = "DELETE FROM keyboard_logs WHERE id = ?;";
    sqlite3_stmt *stmt;
    
    int rc = sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        qWarning() << "Failed to prepare statement:" << sqlite3_errmsg(m_db);
        return false;
    }
    
    sqlite3_bind_int(stmt, 1, id);
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    
    return rc == SQLITE_DONE;
}

bool DatabaseManager::clearAllLogs() {
    const char *sql = "DELETE FROM keyboard_logs;";
    char *errMsg = nullptr;
    int rc = sqlite3_exec(m_db, sql, nullptr, nullptr, &errMsg);
    
    if (rc != SQLITE_OK) {
        qWarning() << "SQL error:" << errMsg;
        sqlite3_free(errMsg);
        return false;
    }
    
    return true;
}

int DatabaseManager::getTotalLogCount() {
    const char *sql = "SELECT COUNT(*) FROM keyboard_logs;";
    sqlite3_stmt *stmt;
    
    int rc = sqlite3_prepare_v2(m_db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return 0;
    }
    
    int count = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        count = sqlite3_column_int(stmt, 0);
    }
    
    sqlite3_finalize(stmt);
    return count;
}

QString DatabaseManager::getLogsAsJSON(int limit) {
    QJsonArray jsonArray;
    QVector<KeyboardLog> logs = getLogs(limit);
    
    for (const auto &log : logs) {
        QJsonObject obj;
        obj["id"] = log.id;
        obj["keyName"] = log.keyName;
        obj["timestamp"] = log.timestamp.toString("yyyy-MM-dd hh:mm:ss");
        obj["description"] = log.description;
        jsonArray.append(obj);
    }
    
    QJsonDocument doc(jsonArray);
    return QString::fromUtf8(doc.toJson());
}

QString DatabaseManager::getLogsByKeyAsJSON(const QString &keyName) {
    QJsonArray jsonArray;
    QVector<KeyboardLog> logs = getLogsByKey(keyName);
    
    for (const auto &log : logs) {
        QJsonObject obj;
        obj["id"] = log.id;
        obj["keyName"] = log.keyName;
        obj["timestamp"] = log.timestamp.toString("yyyy-MM-dd hh:mm:ss");
        obj["description"] = log.description;
        jsonArray.append(obj);
    }
    
    QJsonDocument doc(jsonArray);
    return QString::fromUtf8(doc.toJson());
}
