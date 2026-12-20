#include "SystemInformationProvider.h"

#include <QDir>
#include <QFile>
#include <QRegularExpression>
#include <QSysInfo>

namespace {
QString unavailable()
{
    return QStringLiteral("Not available");
}

QString readTextFile(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return {};
    return QString::fromUtf8(file.readAll());
}

QString memoryLabel(const QString &contents, const QString &key)
{
    const QString value = SystemInformationProvider::parseMemoryValue(contents, key);
    if (value.isEmpty())
        return unavailable();

    bool ok = false;
    const qulonglong kib = value.toULongLong(&ok);
    if (!ok)
        return unavailable();

    const double gib = static_cast<double>(kib) / (1024.0 * 1024.0);
    return QStringLiteral("%1 GiB").arg(gib, 0, 'f', 1);
}

QString graphicsSummary()
{
    const QDir drmDirectory(QStringLiteral("/sys/class/drm"));
    const QStringList candidates = drmDirectory.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
    const QRegularExpression cardName(QStringLiteral("^card[0-9]+$"));

    for (const QString &entry : candidates) {
        if (!cardName.match(entry).hasMatch())
            continue;
        const QString vendor = readTextFile(
            drmDirectory.filePath(entry + QStringLiteral("/device/vendor"))).trimmed().toLower();

        if (vendor.isEmpty())
            continue;
        if (vendor == QStringLiteral("0x8086"))
            return QStringLiteral("Intel graphics device");
        if (vendor == QStringLiteral("0x10de"))
            return QStringLiteral("NVIDIA graphics device");
        if (vendor == QStringLiteral("0x1002"))
            return QStringLiteral("AMD graphics device");
        return QStringLiteral("Graphics device detected");
    }

    return unavailable();
}
}

SystemInformationProvider::SystemInformationProvider(QObject *parent)
    : QObject(parent)
{
    refresh();
}

QString SystemInformationProvider::operatingSystem() const { return m_operatingSystem; }
QString SystemInformationProvider::distributionVersion() const { return m_distributionVersion; }
QString SystemInformationProvider::kernelVersion() const { return m_kernelVersion; }
QString SystemInformationProvider::desktopEnvironment() const { return m_desktopEnvironment; }
QString SystemInformationProvider::sessionType() const { return m_sessionType; }
QString SystemInformationProvider::processor() const { return m_processor; }
QString SystemInformationProvider::architecture() const { return m_architecture; }
QString SystemInformationProvider::totalMemory() const { return m_totalMemory; }
QString SystemInformationProvider::availableMemory() const { return m_availableMemory; }
QString SystemInformationProvider::graphics() const { return m_graphics; }

QString SystemInformationProvider::parseOsReleaseValue(const QString &contents, const QString &key)
{
    const QString prefix = key + QLatin1Char('=');
    const QStringList lines = contents.split(QLatin1Char('\n'));
    for (const QString &line : lines) {
        const QString trimmed = line.trimmed();
        if (!trimmed.startsWith(prefix))
            continue;

        QString value = trimmed.mid(prefix.size()).trimmed();
        if (value.size() >= 2 &&
            ((value.startsWith(QLatin1Char('"')) && value.endsWith(QLatin1Char('"'))) ||
             (value.startsWith(QLatin1Char('\'')) && value.endsWith(QLatin1Char('\''))))) {
            value = value.mid(1, value.size() - 2);
        }
        value.replace(QStringLiteral("\\\""), QStringLiteral("\""));
        value.replace(QStringLiteral("\\\\"), QStringLiteral("\\"));
        return value;
    }
    return {};
}

QString SystemInformationProvider::parseProcessorModel(const QString &contents)
{
    const QStringList lines = contents.split(QLatin1Char('\n'));
    for (const QString &line : lines) {
        const qsizetype separator = line.indexOf(QLatin1Char(':'));
        if (separator < 0)
            continue;
        const QString key = line.left(separator).trimmed();
        if (key == QStringLiteral("model name") || key == QStringLiteral("Hardware")) {
            const QString value = line.mid(separator + 1).trimmed();
            if (!value.isEmpty())
                return value;
        }
    }
    return {};
}

QString SystemInformationProvider::parseMemoryValue(const QString &contents, const QString &key)
{
    const QString prefix = key + QLatin1Char(':');
    const QStringList lines = contents.split(QLatin1Char('\n'));
    for (const QString &line : lines) {
        if (!line.startsWith(prefix))
            continue;
        const QStringList parts = line.mid(prefix.size()).simplified().split(QLatin1Char(' '));
        if (parts.isEmpty())
            return {};
        bool ok = false;
        parts.first().toULongLong(&ok);
        return ok ? parts.first() : QString();
    }
    return {};
}

void SystemInformationProvider::refresh()
{
    const QString osRelease = readTextFile(QStringLiteral("/etc/os-release"));
    const QString prettyName = parseOsReleaseValue(osRelease, QStringLiteral("PRETTY_NAME"));
    const QString name = parseOsReleaseValue(osRelease, QStringLiteral("NAME"));
    m_operatingSystem = !prettyName.isEmpty() ? prettyName : (!name.isEmpty() ? name : unavailable());

    const QString version = parseOsReleaseValue(osRelease, QStringLiteral("VERSION_ID"));
    m_distributionVersion = version.isEmpty() ? unavailable() : version;

    m_kernelVersion = QSysInfo::kernelVersion().isEmpty()
        ? unavailable() : QSysInfo::kernelVersion();

    const QString desktop = qEnvironmentVariable("XDG_CURRENT_DESKTOP");
    m_desktopEnvironment = desktop.isEmpty() ? unavailable() : desktop;

    const QString session = qEnvironmentVariable("XDG_SESSION_TYPE");
    m_sessionType = session.isEmpty() ? unavailable() : session;

    const QString cpuInfo = readTextFile(QStringLiteral("/proc/cpuinfo"));
    const QString cpu = parseProcessorModel(cpuInfo);
    m_processor = cpu.isEmpty() ? unavailable() : cpu;

    const QString architectureValue = QSysInfo::currentCpuArchitecture();
    m_architecture = architectureValue.isEmpty() ? unavailable() : architectureValue;

    const QString memoryInfo = readTextFile(QStringLiteral("/proc/meminfo"));
    m_totalMemory = memoryLabel(memoryInfo, QStringLiteral("MemTotal"));
    m_availableMemory = memoryLabel(memoryInfo, QStringLiteral("MemAvailable"));
    m_graphics = graphicsSummary();

    emit changed();
}
