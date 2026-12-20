#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "softwarecatalogmodel.h"
#include "flatpakcatalogmodel.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QGuiApplication::setApplicationName(QStringLiteral("Micorid Store"));
    QGuiApplication::setOrganizationName(QStringLiteral("Micorid OS"));
    QGuiApplication::setApplicationVersion(QStringLiteral("0.3.0"));

    SoftwareCatalogModel catalogModel;
    FlatpakCatalogModel flatpakCatalogModel;

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("catalogModel"), &catalogModel);
    engine.rootContext()->setContextProperty(QStringLiteral("flatpakCatalogModel"), &flatpakCatalogModel);
    engine.loadFromModule(QStringLiteral("Micorid.Store"), QStringLiteral("Main"));

    if (engine.rootObjects().isEmpty()) {
        return 1;
    }

    return app.exec();
}
