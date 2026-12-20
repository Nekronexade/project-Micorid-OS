#pragma once

#include <QObject>
#include <QVariantList>

class StorageOverviewProvider final : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantList volumes READ volumes NOTIFY volumesChanged)
    Q_PROPERTY(QString lastUpdated READ lastUpdated NOTIFY volumesChanged)

public:
    explicit StorageOverviewProvider(QObject *parent = nullptr);

    QVariantList volumes() const;
    QString lastUpdated() const;

    Q_INVOKABLE void refresh();

    static QString formatBytes(quint64 bytes);
    static quint64 usedBytes(qint64 totalBytes, qint64 freeBytes);
    static int usedPercent(qint64 totalBytes, qint64 freeBytes);

signals:
    void volumesChanged();

private:
    QVariantList m_volumes;
    QString m_lastUpdated;
};
