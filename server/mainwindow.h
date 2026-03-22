#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStringList>

class QTableWidget;
class QTextEdit;
class Server;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

// Главное окно приложения
// Запускает сервер в отдельном потоке
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:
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

private:
    Ui::MainWindow *ui;
    QThread *thread;
    Server *server;

    // Helper functions
    // header - список названий для столбцов
    void createTableHeader(QTableWidget *table, QStringList header);
    // row - список значений для столбцов
    void addRowToTable(QTableWidget *table, QStringList row);
    void appendLineToTextEdit(QTextEdit *textEdit, QString line);
};
#endif // MAINWINDOW_H
