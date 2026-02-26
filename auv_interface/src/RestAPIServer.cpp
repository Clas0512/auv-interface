#include "RestAPIServer.h"
#include "DatabaseManager.h"
#include <QTcpServer>
#include <QTcpSocket>
#include <QDebug>
#include <QUrl>
#include <QUrlQuery>
#include <QJsonDocument>
#include <QJsonObject>

RestAPIServer::RestAPIServer(DatabaseManager *dbManager, QObject *parent)
    : QObject(parent)
    , m_server(nullptr)
    , m_dbManager(dbManager)
    , m_port(8080)
{
}

RestAPIServer::~RestAPIServer() {
    stop();
}

bool RestAPIServer::start(int port) {
    if (m_server) {
        return false;  // Already running
    }

    m_port = port;
    m_server = new QTcpServer(this);
    
    if (!m_server->listen(QHostAddress::LocalHost, port)) {
        qWarning() << "Failed to start REST API server on port" << port;
        delete m_server;
        m_server = nullptr;
        return false;
    }

    connect(m_server, &QTcpServer::newConnection, this, &RestAPIServer::onNewConnection);
    qDebug() << "REST API server started on port" << port;
    return true;
}

void RestAPIServer::stop() {
    if (m_server) {
        m_server->close();
        delete m_server;
        m_server = nullptr;
        qDebug() << "REST API server stopped";
    }
}

void RestAPIServer::onNewConnection() {
    while (m_server->hasPendingConnections()) {
        QTcpSocket *socket = m_server->nextPendingConnection();
        connect(socket, &QTcpSocket::readyRead, this, &RestAPIServer::onReadyRead);
        connect(socket, &QTcpSocket::disconnected, this, &RestAPIServer::onDisconnected);
    }
}

void RestAPIServer::onReadyRead() {
    QTcpSocket *socket = qobject_cast<QTcpSocket *>(sender());
    if (!socket) return;

    QByteArray data = socket->readAll();
    QString request = QString::fromUtf8(data);
    
    qDebug() << "Received request:" << request.split("\r\n").first();
    handleRequest(request, socket);
}

void RestAPIServer::onDisconnected() {
    QTcpSocket *socket = qobject_cast<QTcpSocket *>(sender());
    if (socket) {
        socket->deleteLater();
    }
}

void RestAPIServer::handleRequest(const QString &request, QTcpSocket *socket) {
    QStringList lines = request.split("\r\n");
    if (lines.isEmpty()) {
        sendResponse(socket, 400, "text/plain", "Bad Request");
        return;
    }

    QStringList requestLine = lines[0].split(" ");
    if (requestLine.size() < 2) {
        sendResponse(socket, 400, "text/plain", "Bad Request");
        return;
    }

    QString method = requestLine[0];
    QString path = requestLine[1];
    
    // Parse body for POST requests
    QString body;
    int emptyLineIndex = lines.indexOf("");
    if (emptyLineIndex >= 0 && emptyLineIndex < lines.size() - 1) {
        body = lines[emptyLineIndex + 1];
    }

    // Route requests
    if (method == "GET") {
        if (path.startsWith("/api/logs")) {
            if (path.contains("?key=")) {
                QString keyName = parseQueryParam(path, "key");
                handleGetLogsByKey(socket, keyName);
            } else {
                handleGetLogs(socket, path);
            }
        } else if (path == "/api/stats") {
            handleGetStats(socket);
        } else {
            sendResponse(socket, 404, "text/plain", "Not Found");
        }
    } else if (method == "POST") {
        if (path == "/api/logs") {
            handleAddLog(socket, body);
        } else {
            sendResponse(socket, 404, "text/plain", "Not Found");
        }
    } else if (method == "DELETE") {
        if (path.startsWith("/api/logs/")) {
            QString id = path.mid(10);  // Extract ID from /api/logs/{id}
            handleDeleteLog(socket, id);
        } else if (path == "/api/logs") {
            handleClearLogs(socket);
        } else {
            sendResponse(socket, 404, "text/plain", "Not Found");
        }
    } else {
        sendResponse(socket, 405, "text/plain", "Method Not Allowed");
    }
}

void RestAPIServer::handleGetLogs(QTcpSocket *socket, const QString &query) {
    int limit = 100;
    if (query.contains("?limit=")) {
        QString limitStr = parseQueryParam(query, "limit");
        limit = limitStr.toInt();
        if (limit <= 0 || limit > 1000) limit = 100;
    }
    
    QString jsonResponse = m_dbManager->getLogsAsJSON(limit);
    sendResponse(socket, 200, "application/json", jsonResponse);
}

void RestAPIServer::handleGetLogsByKey(QTcpSocket *socket, const QString &keyName) {
    QString jsonResponse = m_dbManager->getLogsByKeyAsJSON(keyName);
    sendResponse(socket, 200, "application/json", jsonResponse);
}

void RestAPIServer::handleAddLog(QTcpSocket *socket, const QString &body) {
    QJsonDocument doc = QJsonDocument::fromJson(body.toUtf8());
    if (!doc.isObject()) {
        sendResponse(socket, 400, "application/json", "{\"error\": \"Invalid JSON\"}");
        return;
    }

    QJsonObject obj = doc.object();
    QString keyName = obj["keyName"].toString();
    QString description = obj["description"].toString("");

    if (keyName.isEmpty()) {
        sendResponse(socket, 400, "application/json", "{\"error\": \"keyName is required\"}");
        return;
    }

    if (m_dbManager->addLog(keyName, description)) {
        QJsonObject response;
        response["success"] = true;
        response["message"] = "Log added successfully";
        QJsonDocument responseDoc(response);
        sendResponse(socket, 201, "application/json", QString::fromUtf8(responseDoc.toJson()));
    } else {
        sendResponse(socket, 500, "application/json", "{\"error\": \"Failed to add log\"}");
    }
}

void RestAPIServer::handleDeleteLog(QTcpSocket *socket, const QString &id) {
    bool ok;
    int logId = id.toInt(&ok);
    
    if (!ok) {
        sendResponse(socket, 400, "application/json", "{\"error\": \"Invalid log ID\"}");
        return;
    }

    if (m_dbManager->deleteLog(logId)) {
        QJsonObject response;
        response["success"] = true;
        response["message"] = "Log deleted successfully";
        QJsonDocument responseDoc(response);
        sendResponse(socket, 200, "application/json", QString::fromUtf8(responseDoc.toJson()));
    } else {
        sendResponse(socket, 500, "application/json", "{\"error\": \"Failed to delete log\"}");
    }
}

void RestAPIServer::handleClearLogs(QTcpSocket *socket) {
    if (m_dbManager->clearAllLogs()) {
        QJsonObject response;
        response["success"] = true;
        response["message"] = "All logs cleared successfully";
        QJsonDocument responseDoc(response);
        sendResponse(socket, 200, "application/json", QString::fromUtf8(responseDoc.toJson()));
    } else {
        sendResponse(socket, 500, "application/json", "{\"error\": \"Failed to clear logs\"}");
    }
}

void RestAPIServer::handleGetStats(QTcpSocket *socket) {
    QJsonObject stats;
    stats["totalLogs"] = m_dbManager->getTotalLogCount();
    stats["apiVersion"] = "1.0";
    stats["status"] = "running";
    
    QJsonDocument doc(stats);
    sendResponse(socket, 200, "application/json", QString::fromUtf8(doc.toJson()));
}

void RestAPIServer::sendResponse(QTcpSocket *socket, int statusCode, const QString &contentType, const QString &body) {
    QString statusMessage;
    switch (statusCode) {
        case 200: statusMessage = "OK"; break;
        case 201: statusMessage = "Created"; break;
        case 400: statusMessage = "Bad Request"; break;
        case 404: statusMessage = "Not Found"; break;
        case 405: statusMessage = "Method Not Allowed"; break;
        case 500: statusMessage = "Internal Server Error"; break;
        default: statusMessage = "Unknown"; break;
    }

    QString response = QString("HTTP/1.1 %1 %2\r\n").arg(statusCode).arg(statusMessage);
    response += "Content-Type: " + contentType + "\r\n";
    response += "Content-Length: " + QString::number(body.toUtf8().size()) + "\r\n";
    response += "Connection: close\r\n";
    response += "\r\n";
    response += body;

    socket->write(response.toUtf8());
    socket->flush();
}

QString RestAPIServer::parseQueryParam(const QString &query, const QString &param) {
    QUrl url("http://localhost" + query);
    QUrlQuery urlQuery(url);
    return urlQuery.queryItemValue(param);
}

QString RestAPIServer::parseJsonBody(const QString &body) {
    return body;
}
