#include <QtTest>

#include "../src/SystemInformationProvider.h"

class SystemInformationProviderTest final : public QObject
{
    Q_OBJECT

private slots:
    void parsesOsReleaseValues();
    void handlesMissingOsReleaseValues();
    void parsesProcessorModel();
    void handlesMissingProcessorModel();
    void parsesMemoryValues();
    void handlesMalformedMemoryValues();
};

void SystemInformationProviderTest::parsesOsReleaseValues()
{
    const QString fixture = QStringLiteral(
        "NAME=Debian GNU/Linux\n"
        "PRETTY_NAME=\"Debian GNU/Linux 13 (trixie)\"\n"
        "VERSION_ID=\"13\"\n");

    QCOMPARE(SystemInformationProvider::parseOsReleaseValue(fixture, QStringLiteral("PRETTY_NAME")),
             QStringLiteral("Debian GNU/Linux 13 (trixie)"));
    QCOMPARE(SystemInformationProvider::parseOsReleaseValue(fixture, QStringLiteral("VERSION_ID")),
             QStringLiteral("13"));
}

void SystemInformationProviderTest::handlesMissingOsReleaseValues()
{
    QCOMPARE(SystemInformationProvider::parseOsReleaseValue(QStringLiteral("NAME=Debian\n"),
                                                             QStringLiteral("VERSION_ID")), QString());
}

void SystemInformationProviderTest::parsesProcessorModel()
{
    const QString fixture = QStringLiteral(
        "processor : 0\n"
        "model name : Intel(R) Celeron(R) N4020 CPU\n"
        "cpu cores : 2\n");
    QCOMPARE(SystemInformationProvider::parseProcessorModel(fixture),
             QStringLiteral("Intel(R) Celeron(R) N4020 CPU"));
}

void SystemInformationProviderTest::handlesMissingProcessorModel()
{
    QCOMPARE(SystemInformationProvider::parseProcessorModel(QStringLiteral("processor : 0\n")), QString());
}

void SystemInformationProviderTest::parsesMemoryValues()
{
    const QString fixture = QStringLiteral(
        "MemTotal:       3880000 kB\n"
        "MemAvailable:   1200000 kB\n");
    QCOMPARE(SystemInformationProvider::parseMemoryValue(fixture, QStringLiteral("MemTotal")),
             QStringLiteral("3880000"));
    QCOMPARE(SystemInformationProvider::parseMemoryValue(fixture, QStringLiteral("MemAvailable")),
             QStringLiteral("1200000"));
}

void SystemInformationProviderTest::handlesMalformedMemoryValues()
{
    QCOMPARE(SystemInformationProvider::parseMemoryValue(QStringLiteral("MemTotal: unknown kB\n"),
                                                          QStringLiteral("MemTotal")), QString());
}

QTEST_MAIN(SystemInformationProviderTest)
#include "tst_SystemInformationProvider.moc"
