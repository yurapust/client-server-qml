#include "server.h"
#include <QTcpServer>
#include <QTcpSocket>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <algorithm>

Server::Server(int port, QObject *wgt)
    : QObject(wgt),
    server(new QTcpServer(this)),
    port(port)
{
    connect(server, &QTcpServer::newConnection, this, &Server::newConnection);
}

void Server::start() {
    if ( !server->listen(QHostAddress::Any, port) ) {
        emit log("Server Error, Unable to start the server: " + server->errorString());
        server->close();
        return;
    }
    emit log("Server started, waiting for connections...");
}

void Server::newConnection() {
    // New socket
    QTcpSocket *socket = server->nextPendingConnection();
    connect(socket, &QTcpSocket::readyRead, this, &Server::readyRead);
    connect(socket, &QTcpSocket::disconnected, this, &Server::disconnected);
    connect(socket, &QAbstractSocket::errorOccurred, this, &Server::error);

    // Confirmation massage
    QDataStream serverStream(socket);
    serverStream.setVersion(QDataStream::Qt_6_5);
    QJsonObject json;
    json[QStringLiteral("confirmed")] = true;
    serverStream << QJsonDocument(json).toJson();

    // Log
    QHostAddress host = socket->peerAddress();
    QString portStr;
    portStr.setNum( socket->peerPort() );
    emit log("New connection: " + host.toString() + ":" + portStr);
}

void Server::disconnected()
{
    QTcpSocket *senderSocket = (QTcpSocket*)sender();

    emit log("Client " + clients[senderSocket][0] + " disconnected");
    emit clientDisconnected(clients[senderSocket][0]);

    clients.remove(senderSocket);
    senderSocket->deleteLater();
}

void Server::readyRead()
{
    emit log("Message recieved...");

    QTcpSocket *clientSocket = (QTcpSocket*)sender();

    QByteArray jsonData;
    QDataStream socketStream(clientSocket);
    socketStream.setVersion(QDataStream::Qt_6_5);
    for (;;) {
        socketStream.startTransaction();
        socketStream >> jsonData;
        if (socketStream.commitTransaction()) {
            QJsonParseError parseError;
            const QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData, &parseError);
            if (parseError.error == QJsonParseError::NoError && jsonDoc.isObject()) {
                parseMessage(jsonDoc.object(), clientSocket);
            } else {
                emit log("ERROR, Invalid message");
            }
        } else {
            break;
        }
    }
}

void Server::parseMessage(const QJsonObject &json, QTcpSocket *clientSocket)
{
    if (json.contains("ClientId")) { // client connected
        handleClientIdMessage(json, clientSocket);
    }
    else if (json.contains("type")) { // message from client recieved
        handleTypeMessage(json, clientSocket);
    }

}

// Обработка идентификатора клиента
// 1. Если новый клиент подключился - сохраняет данные клиента;
// 2. Если клиент новый или переподключился - высылает сообщение для GUI и подтверждение для клиента
// 3. Если Id клиента уже существует - высылает не подтвержение и разрывает соединение.
void Server::handleClientIdMessage(const QJsonObject &json, QTcpSocket *clientSocket)
{
    auto jv = json.value("ClientId");
    if (jv.isString()) {
        QString id = jv.toString();

        auto host = clientSocket->peerAddress().toString();
        auto port = clientSocket->peerPort();
        QString portStr;
        portStr.setNum(port);

        if (id.isEmpty()) {
            id = host + ":" + portStr;
        }

        auto result = std::find_if(clients.cbegin(), clients.cend(),
                                   [&id](const auto &list){ return list[0] == id;});

        bool connectionConfirmation;
        QStringList list;
        // New client
        if (result == clients.cend()) {
            connectionConfirmation = true;
            clients[clientSocket] << id << host << portStr;
            list << id << host << "Connected";
        }
        else if (result->at(2) == "Disconnected") { // Client reconnected
            connectionConfirmation = true;
        }
        else { // Client with same Id connected
            connectionConfirmation = false;
        }

        if (connectionConfirmation) {
            emit clientConnected(list);
            emit log("Client " + id + " connected");
        }
        else {
            emit log("Client connection error: cliend Id (" + id + ") already exists");
        }

        // Send confirmation
        QDataStream serverStream(clientSocket);
        serverStream.setVersion(QDataStream::Qt_6_5);
        QJsonObject json;
        json[QStringLiteral("clientIdConfirmed")] = connectionConfirmation;
        serverStream << QJsonDocument(json).toJson();

        if ( !connectionConfirmation ) {
            clientSocket->disconnect();
        }
    }
}

void Server::handleTypeMessage(const QJsonObject &json, QTcpSocket *clientSocket)
{
    auto jv = json.value("type");
    if (jv.isString()) {
        // Create new message (row for adding in table)
        QString result;
        QStringList keys = json.keys();
        for (const auto &str : std::as_const(keys)) {
            if (str == "type" || str == "date") {
                continue;
            }
            result += str + " = " + json.value(str).toString() + " ";
        }
        QStringList list;
        list << clients[clientSocket][0] << jv.toString() << result << json.value("date").toString();

        emit addRowToMessageTable(list);
    }
}

void Server::error()
{
    emit log("ERROR");
}

void Server::startClients()
{
    QJsonObject json;
    json[QStringLiteral("CMD")] = QStringLiteral("Start");

    for (auto i = clients.cbegin(), end = clients.cend(); i != end; ++i) {
        QDataStream serverStream(i.key());
        serverStream.setVersion(QDataStream::Qt_6_5);
        serverStream << QJsonDocument(json).toJson();
        emit log("Start client: " + i.value()[0]);
    }
}

void Server::stopClients()
{
    QJsonObject json;
    json[QStringLiteral("CMD")] = QStringLiteral("Stop");

    for (auto i = clients.cbegin(), end = clients.cend(); i != end; ++i) {
        QDataStream serverStream(i.key());
        serverStream.setVersion(QDataStream::Qt_6_5);
        serverStream << QJsonDocument(json).toJson();
        emit log("Stop client: " + i.value()[0]);
    }
}
