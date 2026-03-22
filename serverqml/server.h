#ifndef SERVER_H
#define SERVER_H

#include <QObject>
#include <QMap>

class QTcpServer;
class QTcpSocket;

class Server : public QObject
{
    Q_OBJECT
public:
    Server(int port, QObject *wgt = nullptr);
    void start();

signals:
    void log(QString msg);

    // list[0] - Client ID
    // list[1] - Server IP
    // list[2] - Status (Connected)
    void clientConnected(QStringList list);
    void clientDisconnected(QString clientId);

    // list[0] - Client ID
    // list[1] - Data Type
    // list[2] - Message
    // list[4] - date
    void addRowToMessageTable(QStringList list);

public slots:
    void newConnection();
    void disconnected();
    void readyRead();
    void error();
    void startClients();
    void stopClients();

private:
    QTcpServer *server;
    int port;
    QMap<QTcpSocket*, QStringList> clients;

    void parseMessage(const QJsonObject &json, QTcpSocket *clientSocket);
    void handleClientIdMessage(const QJsonObject &json, QTcpSocket *clientSocket);
    void handleTypeMessage(const QJsonObject &json, QTcpSocket *clientSocket);
};

#endif // SERVER_H
