#pragma once

#include <QObject>
#include <QString>

class SystemInformationProvider final : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString operatingSystem READ operatingSystem NOTIFY changed)
    Q_PROPERTY(QString distributionVersion READ distributionVersion NOTIFY changed)
    Q_PROPERTY(QString kernelVersion READ kernelVersion NOTIFY changed)
    Q_PROPERTY(QString desktopEnvironment READ desktopEnvironment NOTIFY changed)
    Q_PROPERTY(QString sessionType READ sessionType NOTIFY changed)
    Q_PROPERTY(QString processor READ processor NOTIFY changed)
    Q_PROPERTY(QString architecture READ architecture NOTIFY changed)
    Q_PROPERTY(QString totalMemory READ totalMemory NOTIFY changed)
    Q_PROPERTY(QString availableMemory READ availableMemory NOTIFY changed)
    Q_PROPERTY(QString graphics READ graphics NOTIFY changed)

public:
    explicit SystemInformationProvider(QObject *parent = nullptr);

    QString operatingSystem() const;
    QString distributionVersion() const;
    QString kernelVersion() const;
    QString desktopEnvironment() const;
    QString sessionType() const;
    QString processor() const;
    QString architecture() const;
    QString totalMemory() const;
    QString availableMemory() const;
    QString graphics() const;

    Q_INVOKABLE void refresh();

    static QString parseOsReleaseValue(const QString &contents, const QString &key);
    static QString parseProcessorModel(const QString &contents);
    static QString parseMemoryValue(const QString &contents, const QString &key);

signals:
    void changed();

private:
    QString m_operatingSystem;
    QString m_distributionVersion;
    QString m_kernelVersion;
    QString m_desktopEnvironment;
    QString m_sessionType;
    QString m_processor;
    QString m_architecture;
    QString m_totalMemory;
    QString m_availableMemory;
    QString m_graphics;
};
