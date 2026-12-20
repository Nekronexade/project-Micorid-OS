#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "softwarecatalogmodel.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QGuiApplication::setApplicationName(QStringLiteral("Micorid Store"));
    QGuiApplication::setOrganizationName(QStringLiteral("Micorid OS"));
    QGuiApplication::setApplicationVersion(QStringLiteral("0.2.0"));

    SoftwareCatalogModel catalogModel;

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("catalogModel"), &catalogModel);
    engine.loadFromModule(QStringLiteral("Micorid.Store"), QStringLiteral("Main"));

    if (engine.rootObjects().isEmpty()) {
        return 1;
    }

    return app.exec();
}
