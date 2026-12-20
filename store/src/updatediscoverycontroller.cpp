#include "updatediscoverycontroller.h"

#include <PackageKit/Daemon>
#include <PackageKit/Transaction>

#include <QHash>
#include <QStandardPaths>
#include <QStringList>
#include <utility>
#include <algorithm>

UpdateDiscoveryController::UpdateDiscoveryController(QObject *parent)
    : QAbstractListModel(parent)
{
    connect(&m_flatpakProcess,
            qOverload<int, QProcess::ExitStatus>(&QProcess::finished),
            this,
            [this](int exitCode, QProcess::ExitStatus exitStatus) {
                if (m_flatpakProcess.property("requestSerial").toULongLong() != m_requestSerial)
                    return;
                finishFlatpakQuery(exitCode, exitStatus);
            });

    connect(&m_flatpakProcess, &QProcess::errorOccurred, this,
            [this](QProcess::ProcessError error) {
                if (error != QProcess::FailedToStart
                    || m_flatpakProcess.property("requestSerial").toULongLong() != m_requestSerial)
                    return;
                m_flatpakError = QStringLiteral("Flatpak could not be started. Install Flatpak to check Flatpak updates.");
                m_flatpakDone = true;
                finishIfComplete();
            });
}

int UpdateDiscoveryController::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_entries.size();
}

QVariant UpdateDiscoveryController::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_entries.size())
        return {};

    const UpdateEntry &entry = m_entries.at(index.row());
    switch (role) {
    case NameRole: return entry.name;
    case SummaryRole: return entry.summary;
    case PackageIdRole: return entry.packageId;
    case VersionRole: return entry.version;
    case ArchitectureRole: return entry.architecture;
    case InstalledRole: return true;
    case InitialsRole: return entry.initials;
    case OriginRole: return entry.origin;
    case SourceRole: return entry.source;
    default: return {};
    }
}

QHash<int, QByteArray> UpdateDiscoveryController::roleNames() const
{
    return {
        {NameRole, "name"},
        {SummaryRole, "summary"},
        {PackageIdRole, "packageId"},
        {VersionRole, "version"},
        {ArchitectureRole, "architecture"},
        {InstalledRole, "installed"},
        {InitialsRole, "initials"},
        {OriginRole, "origin"},
        {SourceRole, "source"}
    };
}

bool UpdateDiscoveryController::loading() const { return m_loading; }
QString UpdateDiscoveryController::statusMessage() const { return m_statusMessage; }
QString UpdateDiscoveryController::errorMessage() const { return m_errorMessage; }
int UpdateDiscoveryController::count() const { return m_entries.size(); }

void UpdateDiscoveryController::refresh()
{
    ++m_requestSerial;
    if (m_flatpakProcess.state() != QProcess::NotRunning) {
        m_flatpakProcess.kill();
        m_flatpakProcess.waitForFinished(1000);
    }
    if (m_debianTransaction && m_debianTransaction->allowCancel())
        m_debianTransaction->cancel();
    m_debianTransaction.clear();

    beginResetModel();
    m_entries.clear();
    m_allEntries.clear();
    endResetModel();
    emit countChanged();

    m_debianError.clear();
    m_flatpakError.clear();
    setErrorMessage({});
    setStatusMessage(QStringLiteral("Checking Debian and Flatpak for available updates…"));
    setLoading(true);
    m_debianDone = false;
    m_flatpakDone = false;

    startDebianQuery();
    startFlatpakQuery();
}

void UpdateDiscoveryController::search(const QString &term)
{
    const QString cleaned = term.trimmed().left(128);
    if (m_searchTerm == cleaned)
        return;
    m_searchTerm = cleaned;
    rebuildVisibleEntries();
}

void UpdateDiscoveryController::startDebianQuery()
{
    const quint64 request = m_requestSerial;
    PackageKit::Transaction *transaction = PackageKit::Daemon::getUpdates();
    if (!transaction) {
        m_debianError = QStringLiteral("The Debian software service could not check for updates.");
        m_debianDone = true;
        finishIfComplete();
        return;
    }

    m_debianTransaction = transaction;
    connect(transaction,
            &PackageKit::Transaction::package,
            this,
            [this, request](PackageKit::Transaction::Info info,
                            const QString &packageId,
                            const QString &summary) {
                if (request != m_requestSerial || packageId.isEmpty())
                    return;
                switch (info) {
                case PackageKit::Transaction::InfoLow:
                case PackageKit::Transaction::InfoEnhancement:
                case PackageKit::Transaction::InfoNormal:
                case PackageKit::Transaction::InfoBugfix:
                case PackageKit::Transaction::InfoImportant:
                case PackageKit::Transaction::InfoSecurity:
                case PackageKit::Transaction::InfoCritical:
                case PackageKit::Transaction::InfoUpdating:
                    break;
                default:
                    return;
                }
                UpdateEntry entry;
                entry.packageId = packageId;
                entry.name = PackageKit::Daemon::packageName(packageId);
                entry.version = PackageKit::Daemon::packageVersion(packageId);
                entry.architecture = PackageKit::Daemon::packageArch(packageId);
                entry.summary = summary.trimmed().isEmpty()
                    ? QStringLiteral("An updated Debian package is available.")
                    : summary.trimmed();
                entry.initials = entry.name.left(1).toUpper();
                entry.source = QStringLiteral("debian");
                appendEntry(entry);
            });

    connect(transaction,
            &PackageKit::Transaction::errorCode,
            this,
            [this, request](PackageKit::Transaction::Error, const QString &details) {
                if (request != m_requestSerial)
                    return;
                m_debianError = details.trimmed().isEmpty()
                    ? QStringLiteral("Debian's software service reported an update-checking error.")
                    : details.trimmed();
            });

    connect(transaction,
            &PackageKit::Transaction::finished,
            this,
            [this, request](PackageKit::Transaction::Exit status, uint) {
                if (request != m_requestSerial)
                    return;
                if (status != PackageKit::Transaction::ExitSuccess && m_debianError.isEmpty())
                    m_debianError = QStringLiteral("Debian update information could not be read. Check that PackageKit and its APT backend are available.");
                m_debianTransaction.clear();
                finishDebianQuery();
            });
}

void UpdateDiscoveryController::startFlatpakQuery()
{
    const QString executable = QStandardPaths::findExecutable(QStringLiteral("flatpak"));
    if (executable.isEmpty()) {
        m_flatpakError = QStringLiteral("Flatpak is not installed. Debian update checking can still work.");
        m_flatpakDone = true;
        finishIfComplete();
        return;
    }

    m_flatpakProcess.setProgram(executable);
    m_flatpakProcess.setArguments({
        QStringLiteral("remote-ls"),
        QStringLiteral("--updates"),
        QStringLiteral("--user"),
        QStringLiteral("--app"),
        QStringLiteral("--columns=application,name,description,arch,origin")
    });
    m_flatpakProcess.setProperty("requestSerial", QVariant::fromValue<qulonglong>(m_requestSerial));
    m_flatpakProcess.start();
}

void UpdateDiscoveryController::finishDebianQuery()
{
    m_debianDone = true;
    finishIfComplete();
}

void UpdateDiscoveryController::finishFlatpakQuery(int exitCode, QProcess::ExitStatus exitStatus)
{
    if (exitStatus != QProcess::NormalExit || exitCode != 0) {
        const QString details = QString::fromLocal8Bit(m_flatpakProcess.readAllStandardError()).trimmed();
        m_flatpakError = details.isEmpty()
            ? QStringLiteral("Flatpak could not read available updates. Check your configured user software sources.")
            : details;
    } else {
        const QString output = QString::fromLocal8Bit(m_flatpakProcess.readAllStandardOutput());
        for (const QString &line : output.split(QLatin1Char('\n'), Qt::SkipEmptyParts)) {
            const QStringList fields = line.split(QLatin1Char('\t'));
            if (fields.size() < 5)
                continue;

            UpdateEntry entry;
            entry.packageId = fields.at(0).trimmed();
            entry.name = fields.at(1).trimmed();
            entry.summary = fields.at(2).trimmed().isEmpty()
                ? QStringLiteral("An updated Flatpak application is available.")
                : fields.at(2).trimmed();
            // Flatpak remote-ls can report the installed version rather than the remote version.
            // Do not present that value as an available update version.
            entry.version.clear();
            entry.architecture = fields.at(3).trimmed();
            entry.origin = fields.at(4).trimmed();
            entry.initials = entry.name.left(1).toUpper();
            entry.source = QStringLiteral("flatpak");
            if (!entry.packageId.isEmpty())
                appendEntry(entry);
        }
    }
    m_flatpakDone = true;
    finishIfComplete();
}

void UpdateDiscoveryController::appendEntry(const UpdateEntry &entry)
{
    const auto existing = std::find_if(m_allEntries.cbegin(), m_allEntries.cend(),
        [&entry](const UpdateEntry &candidate) {
            return candidate.source == entry.source && candidate.packageId == entry.packageId;
        });
    if (existing != m_allEntries.cend())
        return;

    m_allEntries.push_back(entry);
    rebuildVisibleEntries();
}

void UpdateDiscoveryController::rebuildVisibleEntries()
{
    QVector<UpdateEntry> visible;
    for (const UpdateEntry &entry : std::as_const(m_allEntries)) {
        if (!m_searchTerm.isEmpty()
            && !entry.name.contains(m_searchTerm, Qt::CaseInsensitive)
            && !entry.packageId.contains(m_searchTerm, Qt::CaseInsensitive)
            && !entry.summary.contains(m_searchTerm, Qt::CaseInsensitive))
            continue;
        visible.push_back(entry);
    }

    std::sort(visible.begin(), visible.end(),
        [](const UpdateEntry &left, const UpdateEntry &right) {
            return left.name.compare(right.name, Qt::CaseInsensitive) < 0;
        });

    beginResetModel();
    m_entries = visible;
    endResetModel();
    emit countChanged();
}

void UpdateDiscoveryController::finishIfComplete()
{
    if (!m_debianDone || !m_flatpakDone)
        return;

    setLoading(false);
    QStringList errors;
    if (!m_debianError.isEmpty())
        errors.push_back(QStringLiteral("Debian: ") + m_debianError);
    if (!m_flatpakError.isEmpty())
        errors.push_back(QStringLiteral("Flatpak: ") + m_flatpakError);
    setErrorMessage(errors.join(QLatin1Char('\n')));

    if (m_entries.isEmpty() && errors.isEmpty())
        setStatusMessage(QStringLiteral("You're up to date. No application updates were found."));
    else if (!m_entries.isEmpty())
        setStatusMessage(QStringLiteral("%1 application update(s) found.").arg(m_entries.size()));
    else
        setStatusMessage(QStringLiteral("Update checking finished with one or more source issues."));
}

void UpdateDiscoveryController::setLoading(bool value)
{
    if (m_loading == value) return;
    m_loading = value;
    emit loadingChanged();
}

void UpdateDiscoveryController::setStatusMessage(const QString &value)
{
    if (m_statusMessage == value) return;
    m_statusMessage = value;
    emit statusMessageChanged();
}

void UpdateDiscoveryController::setErrorMessage(const QString &value)
{
    if (m_errorMessage == value) return;
    m_errorMessage = value;
    emit errorMessageChanged();
}
