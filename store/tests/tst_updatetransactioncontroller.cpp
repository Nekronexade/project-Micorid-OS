#include "updatetransactioncontroller.h"

#include <QFile>
#include <QTemporaryDir>
#include <QtTest>

class UpdateTransactionControllerTests final : public QObject
{
    Q_OBJECT

private:
    bool writeFakeFlatpak(const QString &directory, const QByteArray &script)
    {
        QFile executable(directory + QStringLiteral("/flatpak"));
        if (!executable.open(QIODevice::WriteOnly | QIODevice::Truncate))
            return false;
        if (executable.write(script) != script.size())
            return false;
        executable.close();
        return executable.setPermissions(
            QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner
            | QFileDevice::ReadGroup | QFileDevice::ExeGroup
            | QFileDevice::ReadOther | QFileDevice::ExeOther);
    }

    class FakeFlatpakEnvironment final
    {
    public:
        explicit FakeFlatpakEnvironment(const QString &directory, const QString &argumentsPath)
            : m_oldPath(qgetenv("PATH")), m_oldArguments(qgetenv("MICORID_FLATPAK_ARGS"))
        {
            qputenv("PATH", directory.toLocal8Bit() + ':' + m_oldPath);
            qputenv("MICORID_FLATPAK_ARGS", argumentsPath.toLocal8Bit());
        }

        ~FakeFlatpakEnvironment()
        {
            qputenv("PATH", m_oldPath);
            if (m_oldArguments.isNull())
                qunsetenv("MICORID_FLATPAK_ARGS");
            else
                qputenv("MICORID_FLATPAK_ARGS", m_oldArguments);
        }

    private:
        QByteArray m_oldPath;
        QByteArray m_oldArguments;
    };

    QByteArray readArguments(const QString &path)
    {
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly))
            return {};
        return file.readAll();
    }

private slots:
    void updateUsesConfirmedCurrentUserScopeAndExactRef()
    {
        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        const QString argumentsPath = directory.path() + QStringLiteral("/arguments.txt");
        QVERIFY(writeFakeFlatpak(directory.path(),
            "#!/bin/sh\nprintf '%s\\n' \"$@\" > \"$MICORID_FLATPAK_ARGS\"\nexit 0\n"));
        FakeFlatpakEnvironment environment(directory.path(), argumentsPath);

        UpdateTransactionController controller;
        QSignalSpy finished(&controller, &UpdateTransactionController::operationFinished);
        controller.updateFlatpakApp(QStringLiteral("app/org.example.Editor/x86_64/stable"));
        QTRY_COMPARE_WITH_TIMEOUT(finished.count(), 1, 5000);
        QVERIFY(finished.takeFirst().at(0).toBool());
        QCOMPARE(readArguments(argumentsPath),
                 QByteArray("update\n--user\n--noninteractive\n--assumeyes\n--app\n"
                            "app/org.example.Editor/x86_64/stable\n"));
        QVERIFY(!controller.busy());
        QCOMPARE(controller.progress(), 100);
    }

    void rejectsIncompleteFlatpakReference()
    {
        UpdateTransactionController controller;
        controller.updateFlatpakApp(QStringLiteral("--system"));
        QVERIFY(!controller.busy());
        QVERIFY(controller.errorMessage().contains(QStringLiteral("complete application reference")));
    }

    void reportsFlatpakUpdateErrors()
    {
        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        const QString argumentsPath = directory.path() + QStringLiteral("/arguments.txt");
        QVERIFY(writeFakeFlatpak(directory.path(),
            "#!/bin/sh\necho 'simulated update failure' >&2\nexit 17\n"));
        FakeFlatpakEnvironment environment(directory.path(), argumentsPath);

        UpdateTransactionController controller;
        QSignalSpy finished(&controller, &UpdateTransactionController::operationFinished);
        controller.updateFlatpakApp(QStringLiteral("app/org.example.Editor/x86_64/stable"));
        QTRY_COMPARE_WITH_TIMEOUT(finished.count(), 1, 5000);
        QVERIFY(!finished.takeFirst().at(0).toBool());
        QVERIFY(controller.errorMessage().contains(QStringLiteral("simulated update failure")));
        QVERIFY(!controller.busy());
    }
};

QTEST_GUILESS_MAIN(UpdateTransactionControllerTests)
#include "tst_updatetransactioncontroller.moc"
