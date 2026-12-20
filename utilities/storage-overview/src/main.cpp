#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "StorageOverviewProvider.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QGuiApplication::setApplicationName(QStringLiteral("Micorid Storage Overview"));
    QGuiApplication::setOrganizationName(QStringLiteral("Micorid OS"));
    QGuiApplication::setApplicationVersion(QStringLiteral("0.3.0"));

    StorageOverviewProvider storageOverview;
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("storageOverview"), &storageOverview);
    engine.loadFromModule(QStringLiteral("Micorid.Utilities.StorageOverview"), QStringLiteral("Main"));

    if (engine.rootObjects().isEmpty())
        return 1;

    return app.exec();
}
