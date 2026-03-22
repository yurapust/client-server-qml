#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include "servertablemodel.h"
#include "threadedserver.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    qmlRegisterType<ThreadedServer>("ru.qml.threadedserver", 1, 0, "ThreadedServer");
    qmlRegisterType<ServerTableModel>("ru.qml.servertablemodel", 1, 0, "ServerTableModel");

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("serverqml", "Main");

    return app.exec();
}
