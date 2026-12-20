#include "unifiedcatalogmodel.h"

#include "flatpakcatalogmodel.h"
#include "softwarecatalogmodel.h"

#include <QSet>
#include <algorithm>

UnifiedCatalogModel::UnifiedCatalogModel(SoftwareCatalogModel *debianModel,
                                         FlatpakCatalogModel *flatpakModel,
                                         QObject *parent)
    : QAbstractListModel(parent),
      m_debianModel(debianModel),
      m_flatpakModel(flatpakModel)
{
    connectSourceSignals();
    rebuild();
}

int UnifiedCatalogModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_entries.size();
}

QVariant UnifiedCatalogModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_entries.size())
        return {};

    const Entry &entry = m_entries.at(index.row());
    switch (role) {
    case NameRole: return entry.name;
    case SummaryRole: return entry.summary;
    case PackageIdRole: return entry.packageId;
    case VersionRole: return entry.version;
    case ArchitectureRole: return entry.architecture;
    case InstalledRole: return entry.installed;
    case InitialsRole: return entry.initials;
    case OriginRole: return entry.origin;
    case SourceRole: return entry.source;
    default: return {};
    }
}

QHash<int, QByteArray> UnifiedCatalogModel::roleNames() const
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

bool UnifiedCatalogModel::loading() const
{
    return (m_debianModel && m_debianModel->loading())
        || (m_flatpakModel && m_flatpakModel->loading());
}

QString UnifiedCatalogModel::statusMessage() const { return m_statusMessage; }
QString UnifiedCatalogModel::errorMessage() const { return m_errorMessage; }
int UnifiedCatalogModel::count() const { return m_entries.size(); }
QString UnifiedCatalogModel::sourceFilter() const { return m_sourceFilter; }

void UnifiedCatalogModel::refresh()
{
    if (m_debianModel) m_debianModel->refresh();
    if (m_flatpakModel) m_flatpakModel->refresh();
}

void UnifiedCatalogModel::search(const QString &term)
{
    if (m_debianModel) m_debianModel->search(term);
    if (m_flatpakModel) m_flatpakModel->search(term);
}

void UnifiedCatalogModel::setViewMode(const QString &mode)
{
    if (m_debianModel) m_debianModel->setViewMode(mode);
    if (m_flatpakModel) m_flatpakModel->setViewMode(mode);
}

void UnifiedCatalogModel::setSourceFilter(const QString &source)
{
    const QString normalized = source.trimmed().toLower();
    if (normalized != QStringLiteral("all")
        && normalized != QStringLiteral("debian")
        && normalized != QStringLiteral("flatpak")) {
        return;
    }
    if (m_sourceFilter == normalized) return;
    m_sourceFilter = normalized;
    emit sourceFilterChanged();
    rebuild();
}

void UnifiedCatalogModel::connectSourceSignals()
{
    const auto connectModel = [this](QAbstractItemModel *model) {
        if (!model) return;
        connect(model, &QAbstractItemModel::modelReset, this, &UnifiedCatalogModel::rebuild);
        connect(model, &QAbstractItemModel::rowsInserted, this, &UnifiedCatalogModel::rebuild);
        connect(model, &QAbstractItemModel::rowsRemoved, this, &UnifiedCatalogModel::rebuild);
        connect(model, &QAbstractItemModel::dataChanged, this, &UnifiedCatalogModel::rebuild);
        connect(model, &QAbstractItemModel::layoutChanged, this, &UnifiedCatalogModel::rebuild);
    };
    connectModel(m_debianModel);
    connectModel(m_flatpakModel);

    if (m_debianModel) {
        connect(m_debianModel, &SoftwareCatalogModel::loadingChanged, this, [this] {
            emit loadingChanged();
            rebuild();
        });
        connect(m_debianModel, &SoftwareCatalogModel::statusMessageChanged, this, &UnifiedCatalogModel::rebuild);
        connect(m_debianModel, &SoftwareCatalogModel::errorMessageChanged, this, &UnifiedCatalogModel::rebuild);
    }
    if (m_flatpakModel) {
        connect(m_flatpakModel, &FlatpakCatalogModel::loadingChanged, this, [this] {
            emit loadingChanged();
            rebuild();
        });
        connect(m_flatpakModel, &FlatpakCatalogModel::statusMessageChanged, this, &UnifiedCatalogModel::rebuild);
        connect(m_flatpakModel, &FlatpakCatalogModel::errorMessageChanged, this, &UnifiedCatalogModel::rebuild);
    }
}

void UnifiedCatalogModel::rebuild()
{
    QVector<Entry> combined;
    QSet<QString> identities;

    const auto appendModel = [&combined, &identities](QAbstractItemModel *model,
                                                       const QString &source,
                                                       int originRole) {
        if (!model) return;
        for (int row = 0; row < model->rowCount(); ++row) {
            const QModelIndex index = model->index(row, 0);
            Entry entry;
            entry.name = model->data(index, Qt::UserRole + 1).toString();
            entry.summary = model->data(index, Qt::UserRole + 2).toString();
            entry.packageId = model->data(index, Qt::UserRole + 3).toString();
            entry.version = model->data(index, Qt::UserRole + 4).toString();
            entry.architecture = model->data(index, Qt::UserRole + 5).toString();
            entry.installed = model->data(index, Qt::UserRole + 6).toBool();
            entry.initials = model->data(index, Qt::UserRole + 7).toString();
            if (originRole > 0)
                entry.origin = model->data(index, originRole).toString();
            entry.source = source;

            const QString identity = source + QLatin1Char(':') + entry.packageId;
            if (entry.packageId.isEmpty() || identities.contains(identity))
                continue;
            identities.insert(identity);
            combined.push_back(entry);
        }
    };

    if (m_sourceFilter != QStringLiteral("flatpak"))
        appendModel(m_debianModel, QStringLiteral("debian"), 0);
    if (m_sourceFilter != QStringLiteral("debian"))
        appendModel(m_flatpakModel, QStringLiteral("flatpak"), Qt::UserRole + 8);

    std::sort(combined.begin(), combined.end(), [](const Entry &left, const Entry &right) {
        const int nameOrder = left.name.compare(right.name, Qt::CaseInsensitive);
        return nameOrder == 0 ? left.source < right.source : nameOrder < 0;
    });

    beginResetModel();
    m_entries = combined;
    endResetModel();
    emit countChanged();

    const QString debianError = m_debianModel ? m_debianModel->errorMessage() : QString();
    const QString flatpakError = m_flatpakModel ? m_flatpakModel->errorMessage() : QString();
    QStringList errors;
    if (!debianError.isEmpty()) errors << QStringLiteral("Debian: ") + debianError;
    if (!flatpakError.isEmpty()) errors << QStringLiteral("Flatpak: ") + flatpakError;
    setErrorMessage(errors.join(QLatin1Char('\n')));

    if (loading()) {
        setStatusMessage(QStringLiteral("Loading applications from Debian and Flatpak…"));
    } else if (m_entries.isEmpty()) {
        setStatusMessage(QStringLiteral("No applications found in the selected software sources."));
    } else {
        setStatusMessage(QStringLiteral("%1 applications from %2 sources.")
                         .arg(m_entries.size())
                         .arg(m_sourceFilter == QStringLiteral("all") ? 2 : 1));
    }
}

void UnifiedCatalogModel::setStatusMessage(const QString &message)
{
    if (m_statusMessage == message) return;
    m_statusMessage = message;
    emit statusMessageChanged();
}

void UnifiedCatalogModel::setErrorMessage(const QString &message)
{
    if (m_errorMessage == message) return;
    m_errorMessage = message;
    emit errorMessageChanged();
}
