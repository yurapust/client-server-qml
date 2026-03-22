#include "client.h"

#include <QTcpSocket>
#include <QTimer>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <QRandomGenerator>
#include <QDateTime>

Client::Client(const QString &host, int port, QString id, QObject *parent)
    : QObject(parent),
    socket(new QTcpSocket(this)),
    id(id),
    host(host),
    port(port)
{
    connect(socket, &QTcpSocket::connected, this, &Client::connected);
    connect(socket, &QTcpSocket::disconnected, this, &Client::disconnected);
    connect(socket, &QTcpSocket::readyRead, this, &Client::readyRead);
    connect(socket, &QTcpSocket::errorOccurred, this, &Client::error);

    connectToHost();
}

void Client::connectToHost()
{
    socket->connectToHost(host, port);
}

void Client::sendData()
{
    if (socket->state() == QAbstractSocket::ConnectedState) {
        qInfo() << "Sending data to server...";
        QDataStream clientStream(socket);
        clientStream.setVersion(QDataStream::Qt_6_5);

        QJsonObject json = createRandomJson();

        QDateTime dt = QDateTime::currentDateTime();
        json[QStringLiteral("date")] = dt.toString("dd.MM.yyyy hh:mm:ss.zzz");

        clientStream << QJsonDocument(json).toJson();
    }

    int interval = QRandomGenerator::global()->bounded(10, 100);
    timer->setInterval(interval);
}

void Client::sendClientId()
{
    if (socket->state() == QAbstractSocket::ConnectedState) {
        qInfo() << "Sending client id: " << id;
        QDataStream clientStream(socket);
        clientStream.setVersion(QDataStream::Qt_6_5);

        QJsonObject json;
        json[QStringLiteral("ClientId")] = id;

        clientStream << QJsonDocument(json).toJson();
    }
}

void Client::connected()
{
    qInfo() << "Connected to server";
}

void Client::disconnected()
{
    qInfo() << "Disconnected from server";
    stopSendingCicle();
}

void Client::startSendingCicle()
{
    if ( !timer ) {
        timer = new QTimer(this);
        connect(timer, &QTimer::timeout, this, &Client::sendData);
    }
    timer->start(1);
}

void Client::stopSendingCicle()
{
    if ( timer && timer->isActive()) {
        timer->stop();
    }
}

void Client::readyRead()
{
    QByteArray jsonData;
    QDataStream socketStream(socket);
    socketStream.setVersion(QDataStream::Qt_6_5);
    for (;;) {
        socketStream.startTransaction();
        socketStream >> jsonData;
        if (socketStream.commitTransaction()) {
            QJsonParseError parseError;
            const QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData, &parseError);
            if (parseError.error == QJsonParseError::NoError && jsonDoc.isObject()) {
                parseMessage(jsonDoc.object());
            } else {
                qInfo() << "ERROR: Invalid message.";
            }
        } else {
            break;
        }
    }
}

void Client::parseMessage(const QJsonObject &json)
{
    if (json.contains("confirmed")) {
        auto jv = json.value("confirmed");
        if (jv.isBool() && jv.toBool()) {
            qInfo() << "Message recieved: connection confirmed";
            sendClientId();
        }
        else {
            qInfo() << "Message recieved: connection not confirmed, quit ...";
            emit quit();
        }
    }
    else if (json.contains("CMD")) {
        auto jv = json.value("CMD");
        if (jv.isString() && jv.toString() == "Start") {
            qInfo() << "Message recieved: Start";
            startSendingCicle();
        }
        else if (jv.isString() && jv.toString() == "Stop") {
            qInfo() << "Message recieved: Stop";
            stopSendingCicle();
        }
    }
    else if (json.contains("clientIdConfirmed")) {
        auto jv = json.value("clientIdConfirmed");
        if (jv.isBool() && jv.toBool()) {
            qInfo() << "Message recieved: Client Id confirmed";
        }
        else {
            qInfo() << "Message recieved: Client Id not confirmed, quit ...";
            emit quit();
        }
    }
    else {
        qInfo() << "ERROR: Unknown message recieved";
    }
}

void Client::error(QAbstractSocket::SocketError socketError)
{
    qInfo() << "ERROR, try to reconnect...";
    QTimer::singleShot(5000, this, &Client::connectToHost);
}

QJsonObject Client::createRandomJson()
{
    QJsonObject json;

    int random = QRandomGenerator::global()->bounded(0, 3);
    switch(random) {
    case 0:
        json = createNetworkMetricsJson();
        break;
    case 1:
        json = createDeviceStatusJson();
        break;
    case 2:
        json = createLogJson();
        break;
    }

    return json;
}

QJsonObject Client::createNetworkMetricsJson()
{
    QJsonObject json;

    json[QStringLiteral("type")] = QStringLiteral("NetworkMetrics");
    json[QStringLiteral("bandwidth")] = QString::number(100.5);
    json[QStringLiteral("latency")] = QString::number(12.3);
    json[QStringLiteral("packet_loss")] = QString::number(0.01);

    return json;
}

QJsonObject Client::createDeviceStatusJson()
{
    QJsonObject json;

    json[QStringLiteral("type")] = QStringLiteral("DeviceStatus");
    json[QStringLiteral("uptime")] = QString::number(3600);
    json[QStringLiteral("cpu_usage")] = QString::number(25);
    json[QStringLiteral("memory_usage")] = QString::number(60);

    return json;
}

QJsonObject Client::createLogJson()
{
    QJsonObject json;

    json[QStringLiteral("type")] = QStringLiteral("Log");
    json[QStringLiteral("message")] = QStringLiteral("Interface eth0 restarted");
    json[QStringLiteral("severity")] = QStringLiteral("INFO");

    return json;
}
