#pragma once

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <memory>

class DatabaseManager;

class RestAPIServer : public QObject {
    Q_OBJECT

public:
    explicit RestAPIServer(DatabaseManager *dbManager, QObject *parent = nullptr);
    ~RestAPIServer();

    bool start(int port = 8080);
    void stop();
    bool isRunning() const { return m_server != nullptr; }
    int getPort() const { return m_port; }

private slots:
    void onNewConnection();
    void onReadyRead();
    void onDisconnected();

private:
    void handleRequest(const QString &request, QTcpSocket *socket);
    void handleGetLogs(QTcpSocket *socket, const QString &query);
    void handleGetLogsByKey(QTcpSocket *socket, const QString &keyName);
    void handleAddLog(QTcpSocket *socket, const QString &body);
    void handleDeleteLog(QTcpSocket *socket, const QString &id);
    void handleClearLogs(QTcpSocket *socket);
    void handleGetStats(QTcpSocket *socket);
    
    void sendResponse(QTcpSocket *socket, int statusCode, const QString &contentType, const QString &body);
    QString parseQueryParam(const QString &query, const QString &param);
    QString parseJsonBody(const QString &body);

    QTcpServer *m_server;
    DatabaseManager *m_dbManager;
    int m_port;
};
