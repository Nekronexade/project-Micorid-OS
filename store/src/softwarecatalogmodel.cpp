#include "softwarecatalogmodel.h"

#include <PackageKit/Daemon>
#include <PackageKit/Transaction>

#include <QHash>
#include <QPointer>
#include <algorithm>

SoftwareCatalogModel::SoftwareCatalogModel(QObject *parent)
    : QAbstractListModel(parent)
{
    connect(PackageKit::Daemon::global(),
            &PackageKit::Daemon::isRunningChanged,
            this,
            [this]() {
                setBackendAvailable(PackageKit::Daemon::isRunning());
            });
}

int SoftwareCatalogModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_entries.size();
}

QVariant SoftwareCatalogModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_entries.size()) {
        return {};
    }

    const PackageEntry &entry = m_entries.at(index.row());
    switch (role) {
    case NameRole: return entry.name;
    case SummaryRole: return entry.summary;
    case PackageIdRole: return entry.packageId;
    case VersionRole: return entry.version;
    case ArchitectureRole: return entry.architecture;
    case InstalledRole: return entry.installed;
    case InitialsRole: return entry.initials;
    default: return {};
    }
}

QHash<int, QByteArray> SoftwareCatalogModel::roleNames() const
{
    return {
        {NameRole, "name"},
        {SummaryRole, "summary"},
        {PackageIdRole, "packageId"},
        {VersionRole, "version"},
        {ArchitectureRole, "architecture"},
        {InstalledRole, "installed"},
        {InitialsRole, "initials"}
    };
}

bool SoftwareCatalogModel::loading() const { return m_loading; }
bool SoftwareCatalogModel::backendAvailable() const { return m_backendAvailable; }
QString SoftwareCatalogModel::statusMessage() const { return m_statusMessage; }
QString SoftwareCatalogModel::errorMessage() const { return m_errorMessage; }
int SoftwareCatalogModel::count() const { return m_entries.size(); }

void SoftwareCatalogModel::refresh()
{
    runQuery();
}

void SoftwareCatalogModel::search(const QString &term)
{
    const QString cleaned = term.trimmed().left(128);
    if (m_searchTerm == cleaned) {
        return;
    }
    m_searchTerm = cleaned;
    runQuery();
}

void SoftwareCatalogModel::setViewMode(const QString &mode)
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
    runQuery();
}

void SoftwareCatalogModel::runQuery()
{
    const quint64 request = ++m_requestSerial;

    if (m_activeTransaction && m_activeTransaction->allowCancel()) {
        m_activeTransaction->cancel();
    }
    m_activeTransaction.clear();

    PackageKit::Transaction::Filters filters =
        PackageKit::Transaction::FilterApplication
        | PackageKit::Transaction::FilterNewest;

    if (m_viewMode == QStringLiteral("installed")) {
        filters |= PackageKit::Transaction::FilterInstalled;
    } else if (m_viewMode == QStringLiteral("available")) {
        filters |= PackageKit::Transaction::FilterNotInstalled;
    }

    beginResetModel();
    m_entries.clear();
    endResetModel();
    emit countChanged();

    setErrorMessage({});
    setLoading(true);
    setStatusMessage(m_searchTerm.isEmpty()
        ? QStringLiteral("Loading applications from Debian…")
        : QStringLiteral("Searching Debian's software catalogue…"));

    PackageKit::Transaction *transaction = m_searchTerm.isEmpty()
        ? PackageKit::Daemon::getPackages(filters)
        : PackageKit::Daemon::searchNames(m_searchTerm, filters);

    if (!transaction) {
        setLoading(false);
        setBackendAvailable(false);
        setErrorMessage(QStringLiteral("The Debian software service could not start."));
        setStatusMessage(QStringLiteral("The software catalogue is unavailable."));
        return;
    }

    m_activeTransaction = transaction;

    connect(transaction,
            &PackageKit::Transaction::package,
            this,
            [this, request](PackageKit::Transaction::Info info,
                            const QString &packageId,
                            const QString &summary) {
                if (request != m_requestSerial) {
                    return;
                }
                appendPackage(static_cast<uint>(info), packageId, summary);
            });

    connect(transaction,
            &PackageKit::Transaction::errorCode,
            this,
            [this, request](PackageKit::Transaction::Error, const QString &details) {
                if (request != m_requestSerial) {
                    return;
                }
                const QString explanation = details.trimmed().isEmpty()
                    ? QStringLiteral("Debian's software service reported an unknown error.")
                    : details.trimmed();
                setErrorMessage(explanation);
            });

    connect(transaction,
            &PackageKit::Transaction::finished,
            this,
            [this, request](PackageKit::Transaction::Exit status, uint) {
                if (request != m_requestSerial) {
                    return;
                }

                m_activeTransaction.clear();
                setLoading(false);

                if (status == PackageKit::Transaction::ExitSuccess) {
                    setBackendAvailable(true);
                    sortEntries();
                    setStatusMessage(m_entries.isEmpty()
                        ? QStringLiteral("No matching applications were found.")
                        : QStringLiteral("%1 applications found in Debian's software catalogue.")
                              .arg(m_entries.size()));
                } else {
                    setBackendAvailable(PackageKit::Daemon::isRunning());
                    if (m_errorMessage.isEmpty()) {
                        setErrorMessage(QStringLiteral("The catalogue request did not finish successfully. Check that PackageKit and its Debian backend are installed and running."));
                    }
                    setStatusMessage(QStringLiteral("The software catalogue could not be loaded."));
                }
            });
}

void SoftwareCatalogModel::appendPackage(uint info,
                                         const QString &packageId,
                                         const QString &summary)
{
    if (packageId.isEmpty()) {
        return;
    }

    const auto existing = std::find_if(m_entries.cbegin(), m_entries.cend(),
        [&packageId](const PackageEntry &entry) {
            return entry.packageId == packageId;
        });
    if (existing != m_entries.cend()) {
        return;
    }

    PackageEntry entry;
    entry.packageId = packageId;
    entry.name = PackageKit::Daemon::packageName(packageId);
    entry.version = PackageKit::Daemon::packageVersion(packageId);
    entry.architecture = PackageKit::Daemon::packageArch(packageId);
    entry.summary = summary.trimmed().isEmpty()
        ? QStringLiteral("No description is available from the software source.")
        : summary.trimmed();
    entry.installed = info == static_cast<uint>(PackageKit::Transaction::InfoInstalled);
    entry.initials = entry.name.left(1).toUpper();

    const int newRow = m_entries.size();
    beginInsertRows(QModelIndex(), newRow, newRow);
    m_entries.push_back(entry);
    endInsertRows();
    emit countChanged();
}

void SoftwareCatalogModel::sortEntries()
{
    beginResetModel();
    std::sort(m_entries.begin(), m_entries.end(),
        [](const PackageEntry &left, const PackageEntry &right) {
            return left.name.compare(right.name, Qt::CaseInsensitive) < 0;
        });
    endResetModel();
    emit countChanged();
}

void SoftwareCatalogModel::setLoading(bool value)
{
    if (m_loading == value) return;
    m_loading = value;
    emit loadingChanged();
}

void SoftwareCatalogModel::setBackendAvailable(bool value)
{
    if (m_backendAvailable == value) return;
    m_backendAvailable = value;
    emit backendAvailableChanged();
}

void SoftwareCatalogModel::setStatusMessage(const QString &value)
{
    if (m_statusMessage == value) return;
    m_statusMessage = value;
    emit statusMessageChanged();
}

void SoftwareCatalogModel::setErrorMessage(const QString &value)
{
    if (m_errorMessage == value) return;
    m_errorMessage = value;
    emit errorMessageChanged();
}
