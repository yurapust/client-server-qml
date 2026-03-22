#ifndef THREADEDSERVER_H
#define THREADEDSERVER_H

#include <QObject>
#include <QTimer>
#include "server.h"

// Класс для запуска сервера в отдельном потоке и взаимодействия с QML
class ThreadedServer : public QObject {
    Q_OBJECT
public:
    ThreadedServer(QObject *pobj = 0);
    ~ThreadedServer();

    Q_INVOKABLE
    void startClients();
    Q_INVOKABLE
    void stopClients();

signals:
    void startClientsSignal();
    void stopClientsSignal();
    // list - список названий для столбцов
    void setHeaderForClientsTable(QStringList strList);
    // list - список значений для столбцов
    void addOrChangeRowForClientsTable(QStringList strList);
    // list - список названий для столбцов
    void setHeaderForMessagesTable(QStringList strList);
    // list - список значений для столбцов
    void addRowForMessagesTable(QStringList strList);
    void log(QString msg);


private:
    QThread *thread;
    Server *server;

    void setTableHeaders();
    // list[0] - Client ID
    // list[1] - Server IP
    // list[2] - Status (Connected)
    void clientConnected(QStringList list);
    void clientDisconnected(QString clientId);

};

#endif // THREADEDSERVER_H
