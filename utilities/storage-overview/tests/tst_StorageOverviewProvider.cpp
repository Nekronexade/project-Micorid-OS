#include <QtTest>

#include "../src/StorageOverviewProvider.h"

class StorageOverviewProviderTest final : public QObject
{
    Q_OBJECT

private slots:
    void formatsBytes_data()
    {
        QTest::addColumn<quint64>("bytes");
        QTest::addColumn<QString>("expected");
        QTest::newRow("zero") << quint64(0) << QStringLiteral("0 B");
        QTest::newRow("bytes") << quint64(512) << QStringLiteral("512 B");
        QTest::newRow("kibibytes") << quint64(1024) << QStringLiteral("1.0 KiB");
        QTest::newRow("gibibytes") << quint64(1024ULL * 1024ULL * 1024ULL)
                                  << QStringLiteral("1.0 GiB");
    }

    void formatsBytes()
    {
        QFETCH(quint64, bytes);
        QFETCH(QString, expected);
        QCOMPARE(StorageOverviewProvider::formatBytes(bytes), expected);
    }

    void calculatesUsedBytes_data()
    {
        QTest::addColumn<qint64>("total");
        QTest::addColumn<qint64>("free");
        QTest::addColumn<quint64>("expected");
        QTest::newRow("half-used") << qint64(1000) << qint64(500) << quint64(500);
        QTest::newRow("all-used") << qint64(1000) << qint64(0) << quint64(1000);
        QTest::newRow("free-clamped") << qint64(1000) << qint64(1200) << quint64(0);
        QTest::newRow("negative-free") << qint64(1000) << qint64(-1) << quint64(1000);
        QTest::newRow("invalid-total") << qint64(0) << qint64(0) << quint64(0);
    }

    void calculatesUsedBytes()
    {
        QFETCH(qint64, total);
        QFETCH(qint64, free);
        QFETCH(quint64, expected);
        QCOMPARE(StorageOverviewProvider::usedBytes(total, free), expected);
    }

    void calculatesUsedPercent_data()
    {
        QTest::addColumn<qint64>("total");
        QTest::addColumn<qint64>("free");
        QTest::addColumn<int>("expected");
        QTest::newRow("half") << qint64(1000) << qint64(500) << 50;
        QTest::newRow("almost-full") << qint64(1000) << qint64(1) << 100;
        QTest::newRow("empty") << qint64(1000) << qint64(1000) << 0;
        QTest::newRow("invalid-total") << qint64(-1) << qint64(0) << 0;
    }

    void calculatesUsedPercent()
    {
        QFETCH(qint64, total);
        QFETCH(qint64, free);
        QFETCH(int, expected);
        QCOMPARE(StorageOverviewProvider::usedPercent(total, free), expected);
    }
};

QTEST_GUILESS_MAIN(StorageOverviewProviderTest)
#include "tst_StorageOverviewProvider.moc"
