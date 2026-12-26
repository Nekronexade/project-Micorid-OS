#include "flatpakcatalogmodel.h"

#include <QFile>
#include <QTemporaryDir>
#include <QtTest>

class FlatpakCatalogModelTests final : public QObject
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

    class ScopedPath final
    {
    public:
        explicit ScopedPath(const QString &directory)
            : m_oldPath(qgetenv("PATH"))
        {
            qputenv("PATH", (directory.toLocal8Bit() + ':' + m_oldPath));
        }

        ~ScopedPath()
        {
            qputenv("PATH", m_oldPath);
        }

    private:
        QByteArray m_oldPath;
    };

private slots:
    void mergesRemoteAndInstalledApplications()
    {
        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        ScopedPath path(directory.path());
        QVERIFY(writeFakeFlatpak(directory.path(),
            "#!/bin/sh\n"
            "case \"$1\" in\n"
            "  remote-ls)\n"
            "    printf 'org.example.Editor\\tExample Editor\\tText editor\\tstable\\tx86_64\\tflathub\\n'\n"
            "    printf 'org.example.Viewer\\tExample Viewer\\tImage viewer\\tstable\\tx86_64\\tflathub\\n'\n"
            "    ;;\n"
            "  list)\n"
            "    printf 'org.example.Editor\\tExample Editor\\tText editor\\tstable\\tx86_64\\tflathub\\n'\n"
            "    ;;\n"
            "esac\n"));

        FlatpakCatalogModel model;
        model.refresh();
        QTRY_VERIFY_WITH_TIMEOUT(!model.loading(), 5000);
        QCOMPARE(model.count(), 2);

        bool editorInstalled = false;
        bool viewerInstalled = true;
        for (int row = 0; row < model.rowCount(); ++row) {
            const QModelIndex index = model.index(row, 0);
            const QString id = model.data(index, FlatpakCatalogModel::PackageIdRole).toString();
            if (id == QStringLiteral("org.example.Editor"))
                editorInstalled = model.data(index, FlatpakCatalogModel::InstalledRole).toBool();
            if (id == QStringLiteral("org.example.Viewer"))
                viewerInstalled = model.data(index, FlatpakCatalogModel::InstalledRole).toBool();
        }
        QVERIFY(editorInstalled);
        QVERIFY(!viewerInstalled);
        QVERIFY(model.errorMessage().isEmpty());
    }

    void installedQueryFailureIsReported()
    {
        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        ScopedPath path(directory.path());
        QVERIFY(writeFakeFlatpak(directory.path(),
            "#!/bin/sh\n"
            "case \"$1\" in\n"
            "  remote-ls) printf 'org.example.Editor\\tExample Editor\\tText editor\\tstable\\tx86_64\\tflathub\\n' ;;\n"
            "  list) echo 'installed list unavailable' >&2; exit 23 ;;\n"
            "esac\n"));

        FlatpakCatalogModel model;
        model.refresh();
        QTRY_VERIFY_WITH_TIMEOUT(!model.loading(), 5000);
        QCOMPARE(model.count(), 1);
        QVERIFY(model.errorMessage().contains(QStringLiteral("installed list unavailable")));
        QVERIFY(model.statusMessage().contains(QStringLiteral("installed status could not be verified")));
    }
};

QTEST_GUILESS_MAIN(FlatpakCatalogModelTests)
#include "tst_flatpakcatalogmodel.moc"
