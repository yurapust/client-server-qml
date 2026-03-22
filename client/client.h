#ifndef CLIENT_H
#define CLIENT_H

#include <QObject>
#include <QAbstractSocket>

class QTcpSocket;
class QTimer;

class Client : public QObject
{
    Q_OBJECT
public:
    Client(const QString &host, int port, QString id = "", QObject *parent = nullptr);

signals:
    void quit();

private slots:
    void sendData();
    void connected();
    void disconnected();
    void readyRead();
    void error(QAbstractSocket::SocketError socketError);

private:
    QString id;
    QTcpSocket *socket = nullptr;
    QTimer *timer = nullptr;
    QString host;
    int port;

    void sendClientId();
    void parseMessage(const QJsonObject &json);
    void connectToHost();
    void startSendingCicle();
    void stopSendingCicle();
    QJsonObject createNetworkMetricsJson();
    QJsonObject createDeviceStatusJson();
    QJsonObject createLogJson();
    QJsonObject createRandomJson();
};

#endif // CLIENT_H
