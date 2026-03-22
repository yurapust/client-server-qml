#include <QThread>

#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "server.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QStringList header;
    header << "Client ID" << "IP Address" << "Status";
    createTableHeader(ui->connectionsTable, header);

    header.clear();
    header << "Client ID" << "Data Type" << "Message" << "Date";
    createTableHeader(ui->messagesTable, header);

    thread = new QThread;
    server = new Server(12345);
    server->moveToThread(thread);
    connect(thread, &QThread::started, server, &Server::start);
    connect(server, &Server::log, this, &MainWindow::log);
    connect(server, &Server::clientConnected, this, &MainWindow::clientConnected);
    connect(server, &Server::clientDisconnected, this, &MainWindow::clientDisconnected);
    connect(server, &Server::addRowToMessageTable, this, &MainWindow::addRowToMessageTable);
    connect(ui->startButton, &QPushButton::clicked, server, &Server::startClients);
    connect(ui->stopButton, &QPushButton::clicked, server, &Server::stopClients);
    thread->start();
}

MainWindow::~MainWindow()
{
    delete ui;
    thread->quit();
    thread->wait();
    delete thread;
    delete server;
}

void MainWindow::log(QString msg)
{
    appendLineToTextEdit(ui->log, msg);
}

// list[0] - Client ID
// list[1] - Server IP
// list[2] - Status (Connected)
void MainWindow::clientConnected(QStringList list)
{
    auto items = ui->connectionsTable->findItems(list[0], Qt::MatchFixedString);
    if (items.size() == 1) { // Client exists in the table
        // Status
        auto item = ui->connectionsTable->item(items[0]->row(), 2);
        item->setData(Qt::DisplayRole, "Connected");
    }
    else {
        addRowToTable(ui->connectionsTable, list);
    }
}

void MainWindow::clientDisconnected(QString clientId)
{
    auto list = ui->connectionsTable->findItems(clientId, Qt::MatchFixedString);
    if (list.size() == 1) {
        auto item = ui->connectionsTable->item(list[0]->row(), 2);
        item->setData(Qt::DisplayRole, "Disconnected");
    }
}

// list[0] - Client ID
// list[1] - Data Type
// list[2] - Message
// list[4] - date
void MainWindow::addRowToMessageTable(QStringList list)
{
    addRowToTable(ui->messagesTable, list);
}

// header - список названий для столбцов
void MainWindow::createTableHeader(QTableWidget *table, QStringList header)
{
    table->setColumnCount(header.size());
    table->setHorizontalHeaderLabels(header);
}

// row - список значений для столбцов
void MainWindow::addRowToTable(QTableWidget *table, QStringList row)
{
    int rowNumber = table->rowCount();
    table->setRowCount(rowNumber + 1);
    QTableWidgetItem *item;
    size_t columsCount = table->columnCount() > row.size() ? table->columnCount() : row.size();

    for (size_t i = 0; i < columsCount; ++i) {
        item = new QTableWidgetItem(row[i]);
        table->setItem(rowNumber, i, item);
    }
}

void MainWindow::appendLineToTextEdit(QTextEdit *textEdit, QString line)
{
    textEdit->append(line);
}
