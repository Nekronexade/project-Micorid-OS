#pragma once

#include <KQuickConfigModule>
#include <QVariantMap>

class AppearanceModule : public KQuickConfigModule
{
    Q_OBJECT

public:
    AppearanceModule(QObject *parent, const KPluginMetaData &metaData);

    Q_INVOKABLE QVariantMap currentState() const;
    Q_INVOKABLE QVariantMap presets() const;
    Q_INVOKABLE QVariantMap previewAccent(const QString &accent) const;
    Q_INVOKABLE QVariantMap previewWallpaper(const QString &urlOrPath) const;
    Q_INVOKABLE QString applyDefault();
    Q_INVOKABLE QString applyPreset(const QString &name);
    Q_INVOKABLE QString applyManual(const QString &accent);
    Q_INVOKABLE QString applyWallpaper(const QString &urlOrPath);
    Q_INVOKABLE QString setAutoUpdate(bool enabled);

private:
    QString disableWatcherIfActive();
    QString runEngine(const QStringList &arguments, QString *output = nullptr) const;
    QString runSystemd(const QStringList &arguments) const;
};
