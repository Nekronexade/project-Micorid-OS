#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "softwarecatalogmodel.h"
#include "flatpakcatalogmodel.h"
#include "unifiedcatalogmodel.h"
#include "softwaretransactioncontroller.h"
#include "flatpaktransactioncontroller.h"
#include "updatediscoverycontroller.h"
#include "updatetransactioncontroller.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QGuiApplication::setApplicationName(QStringLiteral("Micorid Store"));
    QGuiApplication::setOrganizationName(QStringLiteral("Micorid OS"));
    QGuiApplication::setApplicationVersion(QStringLiteral("0.7.0"));

    SoftwareCatalogModel catalogModel;
    FlatpakCatalogModel flatpakCatalogModel;
    UnifiedCatalogModel unifiedCatalogModel(&catalogModel, &flatpakCatalogModel);
    SoftwareTransactionController transactionController;
    FlatpakTransactionController flatpakTransactionController;
    UpdateDiscoveryController updateDiscoveryController;
    UpdateTransactionController updateTransactionController;

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("catalogModel"), &catalogModel);
    engine.rootContext()->setContextProperty(QStringLiteral("flatpakCatalogModel"), &flatpakCatalogModel);
    engine.rootContext()->setContextProperty(QStringLiteral("unifiedCatalogModel"), &unifiedCatalogModel);
    engine.rootContext()->setContextProperty(QStringLiteral("softwareTransactionController"), &transactionController);
    engine.rootContext()->setContextProperty(QStringLiteral("flatpakTransactionController"), &flatpakTransactionController);
    engine.rootContext()->setContextProperty(QStringLiteral("updateDiscoveryController"), &updateDiscoveryController);
    engine.rootContext()->setContextProperty(QStringLiteral("updateTransactionController"), &updateTransactionController);
    engine.loadFromModule(QStringLiteral("Micorid.Store"), QStringLiteral("Main"));

    if (engine.rootObjects().isEmpty()) {
        return 1;
    }

    return app.exec();
}
