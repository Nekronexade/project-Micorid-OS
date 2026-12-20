#include "StorageOverviewProvider.h"

#include <QDateTime>
#include <QStorageInfo>
#include <algorithm>

namespace {
QString volumeLabel(const QStorageInfo &storage)
{
    const QString displayName = storage.displayName().trimmed();
    if (!displayName.isEmpty())
        return displayName;

    const QString mountPoint = storage.rootPath();
    if (mountPoint == QStringLiteral("/"))
        return QStringLiteral("System volume");
    if (!mountPoint.isEmpty())
        return mountPoint;

    return QStringLiteral("Mounted volume");
}
}

StorageOverviewProvider::StorageOverviewProvider(QObject *parent)
    : QObject(parent)
{
    refresh();
}

QVariantList StorageOverviewProvider::volumes() const
{
    return m_volumes;
}

QString StorageOverviewProvider::lastUpdated() const
{
    return m_lastUpdated;
}

QString StorageOverviewProvider::formatBytes(quint64 bytes)
{
    static const char *units[] = {"B", "KiB", "MiB", "GiB", "TiB", "PiB"};
    double value = static_cast<double>(bytes);
    int unit = 0;

    while (value >= 1024.0 && unit < 5) {
        value /= 1024.0;
        ++unit;
    }

    if (unit == 0)
        return QStringLiteral("%1 B").arg(bytes);

    return QStringLiteral("%1 %2").arg(value, 0, 'f', 1).arg(QString::fromLatin1(units[unit]));
}

quint64 StorageOverviewProvider::usedBytes(qint64 totalBytes, qint64 freeBytes)
{
    if (totalBytes <= 0)
        return 0;

    const quint64 total = static_cast<quint64>(totalBytes);
    const quint64 free = freeBytes < 0 ? 0 : static_cast<quint64>(freeBytes);
    return total - std::min(total, free);
}

int StorageOverviewProvider::usedPercent(qint64 totalBytes, qint64 freeBytes)
{
    if (totalBytes <= 0)
        return 0;

    const double used = static_cast<double>(usedBytes(totalBytes, freeBytes));
    const double percentage = (used / static_cast<double>(totalBytes)) * 100.0;
    return std::clamp(static_cast<int>(percentage + 0.5), 0, 100);
}

void StorageOverviewProvider::refresh()
{
    QVariantList refreshedVolumes;
    const QList<QStorageInfo> mountedVolumes = QStorageInfo::mountedVolumes();

    for (QStorageInfo storage : mountedVolumes) {
        storage.refresh();
        if (!storage.isValid() || !storage.isReady())
            continue;

        const qint64 total = storage.bytesTotal();
        const qint64 free = storage.bytesFree();
        const qint64 available = storage.bytesAvailable();
        if (total <= 0 || free < 0)
            continue;

        const QString mountPoint = storage.rootPath();
        if (mountPoint.isEmpty())
            continue;

        const quint64 used = usedBytes(total, free);
        const QString filesystem = QString::fromUtf8(storage.fileSystemType()).trimmed();

        QVariantMap volume;
        volume.insert(QStringLiteral("label"), volumeLabel(storage));
        volume.insert(QStringLiteral("mountPoint"), mountPoint);
        volume.insert(QStringLiteral("filesystem"), filesystem.isEmpty()
            ? QStringLiteral("Unknown") : filesystem);
        volume.insert(QStringLiteral("totalText"), formatBytes(static_cast<quint64>(total)));
        volume.insert(QStringLiteral("usedText"), formatBytes(used));
        volume.insert(QStringLiteral("freeText"), formatBytes(static_cast<quint64>(free)));
        volume.insert(QStringLiteral("availableText"), formatBytes(
            static_cast<quint64>(std::max<qint64>(0, available))));
        volume.insert(QStringLiteral("usedPercent"), usedPercent(total, free));
        volume.insert(QStringLiteral("readOnly"), storage.isReadOnly());
        volume.insert(QStringLiteral("isRoot"), storage.isRoot());
        refreshedVolumes.append(volume);
    }

    std::sort(refreshedVolumes.begin(), refreshedVolumes.end(),
        [](const QVariant &left, const QVariant &right) {
            const QVariantMap a = left.toMap();
            const QVariantMap b = right.toMap();
            const bool aRoot = a.value(QStringLiteral("isRoot")).toBool();
            const bool bRoot = b.value(QStringLiteral("isRoot")).toBool();
            if (aRoot != bRoot)
                return aRoot;
            return a.value(QStringLiteral("mountPoint")).toString()
                < b.value(QStringLiteral("mountPoint")).toString();
        });

    m_volumes = refreshedVolumes;
    m_lastUpdated = QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd hh:mm"));
    emit volumesChanged();
}
