#include "flatpaktransactioncontroller.h"

#include <QCoreApplication>
#include <QFile>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTest>

namespace {
class FakeFlatpakEnvironment
{
public:
    explicit FakeFlatpakEnvironment(const QString &directory)
        : oldPath(qgetenv("PATH")), oldArgs(qgetenv("MICORID_FLATPAK_ARGS"))
    {
        qputenv("PATH", directory.toLocal8Bit() + ':' + oldPath);
        qputenv("MICORID_FLATPAK_ARGS", (directory + "/arguments.txt").toLocal8Bit());
    }

    ~FakeFlatpakEnvironment()
    {
        qputenv("PATH", oldPath);
        if (oldArgs.isNull()) {
            qunsetenv("MICORID_FLATPAK_ARGS");
        } else {
            qputenv("MICORID_FLATPAK_ARGS", oldArgs);
        }
    }

private:
    QByteArray oldPath;
    QByteArray oldArgs;
};

bool createFakeFlatpak(const QString &directory, const QByteArray &script)
{
    QFile executable(directory + "/flatpak");
    if (!executable.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return false;
    }
    if (executable.write(script) != script.size()) {
        return false;
    }
    executable.close();
    return executable.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner
                                     | QFileDevice::ReadGroup | QFileDevice::ExeGroup
                                     | QFileDevice::ReadOther | QFileDevice::ExeOther);
}

QByteArray capturedArguments(const QString &directory)
{
    QFile file(directory + "/arguments.txt");
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    return file.readAll();
}
}

class FlatpakTransactionControllerTests : public QObject
{
    Q_OBJECT

private slots:
    void installUsesUserScopeAndAssumesYes()
    {
        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        QVERIFY(createFakeFlatpak(directory.path(),
            "#!/bin/sh\nprintf '%s\\n' \"$@\" > \"$MICORID_FLATPAK_ARGS\"\nexit 0\n"));
        FakeFlatpakEnvironment environment(directory.path());

        FlatpakTransactionController controller;
        QSignalSpy finished(&controller, &FlatpakTransactionController::operationFinished);
        controller.installForCurrentUser(QStringLiteral("flathub"), QStringLiteral("org.example.App"));

        QTRY_COMPARE_WITH_TIMEOUT(finished.count(), 1, 5000);
        QVERIFY(finished.takeFirst().at(0).toBool());
        QCOMPARE(capturedArguments(directory.path()),
                 QByteArray("install\n--user\n--noninteractive\n--assumeyes\nflathub\norg.example.App\n"));
    }

    void removeUsesUserScopeAndAssumesYes()
    {
        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        QVERIFY(createFakeFlatpak(directory.path(),
            "#!/bin/sh\nprintf '%s\\n' \"$@\" > \"$MICORID_FLATPAK_ARGS\"\nexit 0\n"));
        FakeFlatpakEnvironment environment(directory.path());

        FlatpakTransactionController controller;
        QSignalSpy finished(&controller, &FlatpakTransactionController::operationFinished);
        controller.removeForCurrentUser(QStringLiteral("org.example.App"));

        QTRY_COMPARE_WITH_TIMEOUT(finished.count(), 1, 5000);
        QVERIFY(finished.takeFirst().at(0).toBool());
        QCOMPARE(capturedArguments(directory.path()),
                 QByteArray("uninstall\n--user\n--noninteractive\n--assumeyes\norg.example.App\n"));
    }

    void rejectsOptionLikeIdentifiers()
    {
        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        QVERIFY(createFakeFlatpak(directory.path(),
            "#!/bin/sh\nprintf '%s\\n' \"$@\" > \"$MICORID_FLATPAK_ARGS\"\nexit 0\n"));
        FakeFlatpakEnvironment environment(directory.path());

        FlatpakTransactionController controller;
        controller.installForCurrentUser(QStringLiteral("--system"), QStringLiteral("org.example.App"));
        QVERIFY(!controller.busy());
        QVERIFY(!controller.errorMessage().isEmpty());
        QVERIFY(!QFile::exists(directory.path() + "/arguments.txt"));

        controller.installForCurrentUser(QStringLiteral("flathub"), QStringLiteral("--system.example"));
        QVERIFY(!controller.busy());
        QVERIFY(!QFile::exists(directory.path() + "/arguments.txt"));
    }

    void retainsFlatpakStandardError()
    {
        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        QVERIFY(createFakeFlatpak(directory.path(),
            "#!/bin/sh\necho 'flatpak backend failure detail' >&2\nexit 23\n"));
        FakeFlatpakEnvironment environment(directory.path());

        FlatpakTransactionController controller;
        QSignalSpy finished(&controller, &FlatpakTransactionController::operationFinished);
        controller.installForCurrentUser(QStringLiteral("flathub"), QStringLiteral("org.example.App"));

        QTRY_COMPARE_WITH_TIMEOUT(finished.count(), 1, 5000);
        QVERIFY(!finished.takeFirst().at(0).toBool());
        QVERIFY(controller.errorMessage().contains(QStringLiteral("flatpak backend failure detail")));
    }
};

QTEST_GUILESS_MAIN(FlatpakTransactionControllerTests)
#include "tst_flatpaktransactioncontroller.moc"
