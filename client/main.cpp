#include <QCoreApplication>

#include "client.h"

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    QString cliendId;
    if (argc > 1) {
        cliendId = argv[1];
    }
    Client client("localhost", 12345, cliendId);

    QObject::connect(&client, &Client::quit, &a, &QCoreApplication::quit);

    return a.exec();
}
