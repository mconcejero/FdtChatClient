#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "AppController.h"
#include "Db.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QCoreApplication::setOrganizationName("FusionDataTech");
    QCoreApplication::setApplicationName("FDT Chat Client");

    Db::instance().open();

    AppController appController;

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("appController", &appController);

    const QUrl url(u"qrc:/FdtChatClient/src/qml/Main.qml"_qs);
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);
    engine.load(url);

    return app.exec();
}