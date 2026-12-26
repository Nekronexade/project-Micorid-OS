#include "flatpakcatalogmodel.h"

#include <QFileInfo>
#include <QHash>
#include <QSet>
#include <QStandardPaths>
#include <QTimer>
#include <utility>
#include <algorithm>

FlatpakCatalogModel::FlatpakCatalogModel(QObject *parent)
    : QAbstractListModel(parent)
{
    connect(&m_process,
            qOverload<int, QProcess::ExitStatus>(&QProcess::finished),
            this,
            [this](int exitCode, QProcess::ExitStatus exitStatus) {
                if (m_process.property("requestSerial").toULongLong() != m_requestSerial) {
                    return;
                }
                if (exitStatus != QProcess::NormalExit || exitCode != 0) {
                    const QString details = QString::fromLocal8Bit(m_process.readAllStandardError()).trimmed();
                    if (m_process.property("installedPhase").toBool()) {
                        m_installedQueryFailed = true;
                    } else {
                        m_remoteQueryFailed = true;
                    }
                    if (!details.isEmpty()) {
                        setErrorMessage(details);
                    }
                } else {
                    readCommandOutput(m_process.property("installedPhase").toBool());
                }

                if (!m_process.property("installedPhase").toBool()
                    && m_viewMode != QStringLiteral("installed")) {
                    startCommand({
                        QStringLiteral("list"),
                        QStringLiteral("--user"),
                        QStringLiteral("--app"),
                        QStringLiteral("--columns=application,name,description,version,arch,origin")
                    }, true);
                } else {
                    finishQuery();
                }
            });

    connect(&m_process, &QProcess::errorOccurred, this,
            [this](QProcess::ProcessError error) {
                if (error == QProcess::FailedToStart) {
                    setBackendAvailable(false);
                    setLoading(false);
                    setErrorMessage(QStringLiteral("Flatpak could not be started. Install the Flatpak package to use this catalogue."));
                    setStatusMessage(QStringLiteral("Flatpak is not available on this computer."));
                }
            });
}

int FlatpakCatalogModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_entries.size();
}

QVariant FlatpakCatalogModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_entries.size()) {
        return {};
    }

    const AppEntry &entry = m_entries.at(index.row());
    switch (role) {
    case NameRole: return entry.name;
    case SummaryRole: return entry.summary;
    case PackageIdRole: return entry.appId;
    case VersionRole: return entry.branch;
    case ArchitectureRole: return entry.architecture;
    case InstalledRole: return entry.installed;
    case InitialsRole: return entry.initials;
    case OriginRole: return entry.origin;
    default: return {};
    }
}

QHash<int, QByteArray> FlatpakCatalogModel::roleNames() const
{
    return {
        {NameRole, "name"},
        {SummaryRole, "summary"},
        {PackageIdRole, "packageId"},
        {VersionRole, "version"},
        {ArchitectureRole, "architecture"},
        {InstalledRole, "installed"},
        {InitialsRole, "initials"},
        {OriginRole, "origin"}
    };
}

bool FlatpakCatalogModel::loading() const { return m_loading; }
bool FlatpakCatalogModel::backendAvailable() const { return m_backendAvailable; }
QString FlatpakCatalogModel::statusMessage() const { return m_statusMessage; }
QString FlatpakCatalogModel::errorMessage() const { return m_errorMessage; }
int FlatpakCatalogModel::count() const { return m_entries.size(); }

void FlatpakCatalogModel::refresh()
{
    runQuery();
}

void FlatpakCatalogModel::search(const QString &term)
{
    const QString cleaned = term.trimmed().left(128);
    if (m_searchTerm == cleaned) {
        return;
    }
    m_searchTerm = cleaned;
    if (m_hasLoadedCatalogue) {
        rebuildVisibleEntries();
    } else {
        runQuery();
    }
}

void FlatpakCatalogModel::setViewMode(const QString &mode)
{
    const QString normalized = mode.toLower();
    if (normalized != QStringLiteral("all")
        && normalized != QStringLiteral("installed")
        && normalized != QStringLiteral("available")) {
        return;
    }
    if (m_viewMode == normalized) {
        return;
    }
    m_viewMode = normalized;
    if (m_hasLoadedCatalogue) {
        rebuildVisibleEntries();
    } else {
        runQuery();
    }
}

void FlatpakCatalogModel::runQuery()
{
    ++m_requestSerial;
    if (m_process.state() != QProcess::NotRunning) {
        m_process.kill();
        m_process.waitForFinished(1000);
    }

    m_hasLoadedCatalogue = false;
    m_remoteEntries.clear();
    m_installedEntries.clear();
    m_remoteQueryFailed = false;
    m_installedQueryFailed = false;
    beginResetModel();
    m_entries.clear();
    endResetModel();
    emit countChanged();

    setErrorMessage({});
    setLoading(true);
    setStatusMessage(QStringLiteral("Reading applications from your Flatpak sources…"));

    const QString executable = QStandardPaths::findExecutable(QStringLiteral("flatpak"));
    if (executable.isEmpty()) {
        setBackendAvailable(false);
        setLoading(false);
        setErrorMessage(QStringLiteral("Flatpak is not installed. Install the Flatpak package to browse Flatpak applications."));
        setStatusMessage(QStringLiteral("Flatpak is not available on this computer."));
        return;
    }

    m_process.setProgram(executable);
    if (m_viewMode == QStringLiteral("installed")) {
        startCommand({
            QStringLiteral("list"),
            QStringLiteral("--user"),
            QStringLiteral("--app"),
            QStringLiteral("--columns=application,name,description,branch,arch,origin")
        }, true);
    } else {
        startCommand({
            QStringLiteral("remote-ls"),
            QStringLiteral("--user"),
            QStringLiteral("--app"),
            QStringLiteral("--columns=application,name,description,branch,arch,origin")
        }, false);
    }
}

void FlatpakCatalogModel::startCommand(const QStringList &arguments, bool installedPhase)
{
    m_process.setProperty("installedPhase", installedPhase);
    m_process.setProperty("requestSerial", QVariant::fromValue<qulonglong>(m_requestSerial));
    m_process.setArguments(arguments);
    m_process.start();
}

void FlatpakCatalogModel::readCommandOutput(bool installedPhase)
{
    const QString output = QString::fromLocal8Bit(m_process.readAllStandardOutput());
    QVector<AppEntry> &target = installedPhase ? m_installedEntries : m_remoteEntries;

    for (const QString &line : output.split(QLatin1Char('\n'), Qt::SkipEmptyParts)) {
        const QStringList fields = line.split(QLatin1Char('\t'));
        if (fields.size() < 6) {
            continue;
        }

        AppEntry entry;
        entry.appId = fields.at(0).trimmed();
        entry.name = fields.at(1).trimmed();
        entry.summary = fields.at(2).trimmed();
        entry.branch = fields.at(3).trimmed();
        entry.architecture = fields.at(4).trimmed();
        entry.origin = fields.at(5).trimmed();
        entry.installed = installedPhase;
        entry.initials = entry.name.left(1).toUpper();

        if (entry.appId.isEmpty()) {
            continue;
        }
        const auto duplicate = std::find_if(target.cbegin(), target.cend(),
            [&entry](const AppEntry &existing) {
                return existing.appId == entry.appId;
            });
        if (duplicate == target.cend()) {
            target.push_back(entry);
        }
    }
}

void FlatpakCatalogModel::finishQuery()
{
    setLoading(false);
    setBackendAvailable(true);
    m_hasLoadedCatalogue = true;
    rebuildVisibleEntries();

    if (m_remoteQueryFailed && m_installedQueryFailed) {
        setErrorMessage(QStringLiteral("Flatpak could not read application listings. Check that a software source is configured and try again."));
        setStatusMessage(QStringLiteral("The Flatpak catalogue could not be loaded."));
    } else if (m_remoteQueryFailed) {
        setStatusMessage(QStringLiteral("Installed Flatpak applications are shown, but remote listings could not be read."));
    } else if (m_installedQueryFailed) {
        if (m_errorMessage.isEmpty()) {
            setErrorMessage(QStringLiteral("Installed Flatpak application status could not be read."));
        }
        setStatusMessage(QStringLiteral("Remote Flatpak applications are shown, but installed status could not be verified. Refresh before installing or removing apps."));
    } else if (m_entries.isEmpty()) {
        setStatusMessage(QStringLiteral("No Flatpak applications were found. Add a Flatpak software source to browse available apps."));
    } else {
        setStatusMessage(QStringLiteral("%1 Flatpak applications found.").arg(m_entries.size()));
    }
}

void FlatpakCatalogModel::rebuildVisibleEntries()
{
    QHash<QString, AppEntry> installedById;
    for (const AppEntry &entry : std::as_const(m_installedEntries)) {
        installedById.insert(entry.appId, entry);
    }

    QVector<AppEntry> combined;
    if (m_viewMode != QStringLiteral("installed")) {
        for (AppEntry entry : std::as_const(m_remoteEntries)) {
            const auto installed = installedById.constFind(entry.appId);
            entry.installed = installed != installedById.cend();
            if (entry.installed) {
                entry = installed.value();
            }
            combined.push_back(entry);
        }
    }

    if (m_viewMode != QStringLiteral("available")) {
        for (const AppEntry &entry : std::as_const(m_installedEntries)) {
            const bool alreadyPresent = std::any_of(combined.cbegin(), combined.cend(),
                [&entry](const AppEntry &existing) { return existing.appId == entry.appId; });
            if (!alreadyPresent) {
                combined.push_back(entry);
            }
        }
    }

    if (m_viewMode == QStringLiteral("available")) {
        combined.erase(std::remove_if(combined.begin(), combined.end(),
            [](const AppEntry &entry) { return entry.installed; }), combined.end());
    }

    if (!m_searchTerm.isEmpty()) {
        combined.erase(std::remove_if(combined.begin(), combined.end(),
            [this](const AppEntry &entry) {
                return !entry.name.contains(m_searchTerm, Qt::CaseInsensitive)
                    && !entry.appId.contains(m_searchTerm, Qt::CaseInsensitive)
                    && !entry.summary.contains(m_searchTerm, Qt::CaseInsensitive);
            }), combined.end());
    }

    std::sort(combined.begin(), combined.end(),
        [](const AppEntry &left, const AppEntry &right) {
            return left.name.compare(right.name, Qt::CaseInsensitive) < 0;
        });

    beginResetModel();
    m_entries = combined;
    endResetModel();
    emit countChanged();
}

void FlatpakCatalogModel::setLoading(bool value)
{
    if (m_loading == value) return;
    m_loading = value;
    emit loadingChanged();
}

void FlatpakCatalogModel::setBackendAvailable(bool value)
{
    if (m_backendAvailable == value) return;
    m_backendAvailable = value;
    emit backendAvailableChanged();
}

void FlatpakCatalogModel::setStatusMessage(const QString &value)
{
    if (m_statusMessage == value) return;
    m_statusMessage = value;
    emit statusMessageChanged();
}

void FlatpakCatalogModel::setErrorMessage(const QString &value)
{
    if (m_errorMessage == value) return;
    m_errorMessage = value;
    emit errorMessageChanged();
}
