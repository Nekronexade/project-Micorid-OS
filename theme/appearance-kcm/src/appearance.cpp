#include "appearance.h"

#include <KPluginFactory>
#include <KLocalizedString>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QUrl>

K_PLUGIN_CLASS_WITH_JSON(AppearanceModule, "kcm_micorid_horizon.json")

namespace
{
const QMap<QString, QString> presetColours{
    {QStringLiteral("midnight-aurora"), QStringLiteral("#4E91C4")},
    {QStringLiteral("warm-pearl"), QStringLiteral("#C58B55")},
    {QStringLiteral("copper-night"), QStringLiteral("#C77B55")},
    {QStringLiteral("ocean-glass"), QStringLiteral("#3EAAA3")},
    {QStringLiteral("violet-dusk"), QStringLiteral("#9277C8")},
};
}

AppearanceModule::AppearanceModule(QObject *parent, const KPluginMetaData &metaData)
    : KQuickConfigModule(parent, metaData)
{
}

QString AppearanceModule::runEngine(const QStringList &arguments, QString *output) const
{
    const QString python = QStandardPaths::findExecutable(QStringLiteral("python3"));
    if (python.isEmpty()) {
        return i18n("Python 3 is required by the Micorid Horizon palette engine.");
    }

    QProcess process;
    process.setProgram(python);
    process.setArguments(QStringList{QStringLiteral(MICORID_HORIZON_ENGINE_PATH)} + arguments);
    process.start();
    if (!process.waitForStarted(5000)) {
        return i18n("Could not start the Micorid Horizon palette engine.");
    }
    if (!process.waitForFinished(30000)) {
        process.kill();
        process.waitForFinished();
        return i18n("The palette operation timed out.");
    }

    const QString stdoutText = QString::fromUtf8(process.readAllStandardOutput()).trimmed();
    const QString stderrText = QString::fromUtf8(process.readAllStandardError()).trimmed();
    if (output) {
        *output = stdoutText;
    }
    if (process.exitStatus() != QProcess::NormalExit || process.exitCode() != 0) {
        return stderrText.isEmpty() ? i18n("The palette engine could not complete the operation.") : stderrText;
    }
    return {};
}

QString AppearanceModule::runSystemd(const QStringList &arguments) const
{
    const QString systemctl = QStandardPaths::findExecutable(QStringLiteral("systemctl"));
    if (systemctl.isEmpty()) {
        return i18n("systemctl is unavailable; automatic wallpaper updates cannot be enabled.");
    }
    QProcess process;
    process.setProgram(systemctl);
    process.setArguments(QStringList{QStringLiteral("--user")} + arguments);
    process.start();
    if (!process.waitForFinished(15000) || process.exitCode() != 0) {
        const QString error = QString::fromUtf8(process.readAllStandardError()).trimmed();
        return error.isEmpty() ? i18n("Could not update the user wallpaper watcher.") : error;
    }
    return {};
}

QVariantMap AppearanceModule::previewAccent(const QString &accent) const
{
    static const QRegularExpression hexColour(QStringLiteral("^#?[0-9A-Fa-f]{6}$"));
    if (!hexColour.match(accent).hasMatch()) {
        return {{QStringLiteral("error"), i18n("Enter a six-digit hexadecimal colour.")}};
    }
    QString output;
    const QString error = runEngine({QStringLiteral("preview"), QStringLiteral("--accent"), accent}, &output);
    if (!error.isEmpty()) {
        return {{QStringLiteral("error"), error}};
    }
    const QJsonDocument document = QJsonDocument::fromJson(output.toUtf8());
    return document.isObject() ? document.object().toVariantMap()
                               : QVariantMap{{QStringLiteral("error"), i18n("The palette preview was invalid.")}};
}

QVariantMap AppearanceModule::previewWallpaper(const QString &urlOrPath) const
{
    const QUrl url(urlOrPath);
    const QString path = url.isLocalFile() ? url.toLocalFile() : urlOrPath;
    const QFileInfo file(path);
    if (!file.isFile() || !file.isReadable()) {
        return {{QStringLiteral("error"), i18n("Choose a readable local wallpaper image.")}};
    }
    QString output;
    const QString error = runEngine({QStringLiteral("preview"), QStringLiteral("--wallpaper"), file.absoluteFilePath()}, &output);
    if (!error.isEmpty()) {
        return {{QStringLiteral("error"), error}};
    }
    const QJsonDocument document = QJsonDocument::fromJson(output.toUtf8());
    return document.isObject() ? document.object().toVariantMap()
                               : QVariantMap{{QStringLiteral("error"), i18n("The wallpaper preview was invalid.")}};
}

QString AppearanceModule::disableWatcherIfActive()
{
    const QVariantMap state = currentState();
    if (state.contains(QStringLiteral("error"))) {
        return state.value(QStringLiteral("error")).toString();
    }
    if (state.value(QStringLiteral("auto_update")).toBool()) {
        return setAutoUpdate(false);
    }
    return {};
}

QVariantMap AppearanceModule::currentState() const
{
    QString output;
    const QString error = runEngine({QStringLiteral("status")}, &output);
    if (!error.isEmpty()) {
        return {{QStringLiteral("error"), error}};
    }
    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(output.toUtf8(), &parseError);
    if (parseError.error != QJsonParseError::NoError || !document.isObject()) {
        return {{QStringLiteral("error"), i18n("The palette engine returned invalid status data.")}};
    }
    return document.object().toVariantMap();
}

QVariantMap AppearanceModule::presets() const
{
    QString output;
    const QString error = runEngine({QStringLiteral("presets")}, &output);
    if (!error.isEmpty()) {
        return {{QStringLiteral("error"), error}};
    }
    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(output.toUtf8(), &parseError);
    if (parseError.error != QJsonParseError::NoError || !document.isObject()) {
        return {{QStringLiteral("error"), i18n("The palette engine returned invalid preset data.")}};
    }
    return document.object().toVariantMap();
}

QString AppearanceModule::applyDefault()
{
    if (const QString error = disableWatcherIfActive(); !error.isEmpty()) {
        return error;
    }
    if (const QString error = runEngine({QStringLiteral("mode"), QStringLiteral("default")}); !error.isEmpty()) {
        return error;
    }
    return runEngine({QStringLiteral("apply")});
}

QString AppearanceModule::applyPreset(const QString &name)
{
    const QVariantMap availablePresets = presets();
    if (availablePresets.contains(QStringLiteral("error"))) {
        return availablePresets.value(QStringLiteral("error")).toString();
    }
    if (!availablePresets.contains(name)) {
        return i18n("Unknown Horizon colour preset.");
    }
    if (const QString error = disableWatcherIfActive(); !error.isEmpty()) {
        return error;
    }
    if (const QString error = runEngine({QStringLiteral("preset"), name}); !error.isEmpty()) {
        return error;
    }
    return runEngine({QStringLiteral("apply")});
}

QString AppearanceModule::applyManual(const QString &accent)
{
    static const QRegularExpression hexColour(QStringLiteral("^#?[0-9A-Fa-f]{6}$"));
    if (!hexColour.match(accent).hasMatch()) {
        return i18n("Enter a six-digit hexadecimal colour, such as #4E91C4.");
    }
    if (const QString error = disableWatcherIfActive(); !error.isEmpty()) {
        return error;
    }
    if (const QString error = runEngine({QStringLiteral("manual"), accent}); !error.isEmpty()) {
        return error;
    }
    return runEngine({QStringLiteral("apply")});
}

QString AppearanceModule::applyWallpaper(const QString &urlOrPath)
{
    const QUrl url(urlOrPath);
    const QString path = url.isLocalFile() ? url.toLocalFile() : urlOrPath;
    const QFileInfo file(path);
    if (!file.isFile() || !file.isReadable()) {
        return i18n("Choose a readable local wallpaper image.");
    }
    if (const QString error = runEngine({QStringLiteral("mode"), QStringLiteral("wallpaper")}); !error.isEmpty()) {
        return error;
    }
    return runEngine({QStringLiteral("apply"), QStringLiteral("--wallpaper"), file.absoluteFilePath()});
}

QString AppearanceModule::setAutoUpdate(bool enabled)
{
    if (enabled && currentState().value(QStringLiteral("mode")).toString() != QStringLiteral("wallpaper")) {
        return i18n("Apply wallpaper colours before enabling automatic wallpaper updates.");
    }
    const QStringList action = enabled
        ? QStringList{QStringLiteral("enable"), QStringLiteral("--now"), QStringLiteral("micorid-horizon-wallpaper.path")}
        : QStringList{QStringLiteral("disable"), QStringLiteral("--now"), QStringLiteral("micorid-horizon-wallpaper.path")};

    if (enabled) {
        if (const QString error = runSystemd({QStringLiteral("daemon-reload")}); !error.isEmpty()) {
            return error;
        }
        if (const QString error = runSystemd(action); !error.isEmpty()) {
            return error;
        }
        if (const QString error = runEngine({QStringLiteral("auto-update"), QStringLiteral("on")}); !error.isEmpty()) {
            runSystemd({QStringLiteral("disable"), QStringLiteral("--now"), QStringLiteral("micorid-horizon-wallpaper.path")});
            return error;
        }
        return {};
    }

    if (const QString error = runEngine({QStringLiteral("auto-update"), QStringLiteral("off")}); !error.isEmpty()) {
        return error;
    }
    return runSystemd(action);
}

#include "appearance.moc"
