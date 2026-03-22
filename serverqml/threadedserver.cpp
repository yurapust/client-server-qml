#include "threadedserver.h"

#include <QDebug>
#include <QThread>

ThreadedServer::ThreadedServer(QObject *pobj) : QObject(pobj)
{
    thread = new QThread;
    server = new Server(12345);
    server->moveToThread(thread);

    connect(thread, &QThread::started, server, &Server::start);
    connect(server, &Server::log, this, &ThreadedServer::log);
    connect(server, &Server::clientConnected, this, &ThreadedServer::clientConnected);
    connect(server, &Server::clientDisconnected, this, &ThreadedServer::clientDisconnected);
    connect(server, &Server::addRowToMessageTable, this, &ThreadedServer::addRowForMessagesTable);
    connect(this, &ThreadedServer::startClientsSignal, server, &Server::startClients);
    connect(this, &ThreadedServer::stopClientsSignal, server, &Server::stopClients);
    thread->start();

    QTimer::singleShot(1, this, &ThreadedServer::setTableHeaders);
}

ThreadedServer::~ThreadedServer()
{
    thread->quit();
    thread->wait();
    delete thread;
    delete server;
}

void ThreadedServer::startClients()
{
    emit startClientsSignal();
}

void ThreadedServer::stopClients()
{
    emit stopClientsSignal();
}

// list[0] - Client ID
// list[1] - Server IP
// list[2] - Status (Connected)
void ThreadedServer::clientConnected(QStringList list)
{
    emit addOrChangeRowForClientsTable(list);
}

void ThreadedServer::clientDisconnected(QString clientId)
{
    QStringList list;
    list << clientId << "ip" << "Disconnected";
    emit addOrChangeRowForClientsTable(list);
}

void ThreadedServer::setTableHeaders()
{
    QStringList header;
    header << "Client ID" << "IP Address" << "Status";
    emit setHeaderForClientsTable(header);

    header.clear();
    header << "Client ID" << "Data Type" << "Message" << "Date";
    emit setHeaderForMessagesTable(header);
}
