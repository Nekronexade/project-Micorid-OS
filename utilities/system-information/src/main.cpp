#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "SystemInformationProvider.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QGuiApplication::setApplicationName(QStringLiteral("Micorid System Information"));
    QGuiApplication::setOrganizationName(QStringLiteral("Micorid OS"));
    QGuiApplication::setApplicationVersion(QStringLiteral("0.2.0"));

    SystemInformationProvider systemInformation;
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("systemInformation"), &systemInformation);
    engine.loadFromModule(QStringLiteral("Micorid.Utilities.SystemInformation"), QStringLiteral("Main"));

    if (engine.rootObjects().isEmpty())
        return 1;

    return app.exec();
}
