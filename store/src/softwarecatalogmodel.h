#pragma once

#include <QAbstractListModel>
#include <QPointer>
#include <QString>
#include <QVector>

namespace PackageKit {
class Transaction;
}

class SoftwareCatalogModel final : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(bool loading READ loading NOTIFY loadingChanged)
    Q_PROPERTY(bool backendAvailable READ backendAvailable NOTIFY backendAvailableChanged)
    Q_PROPERTY(QString statusMessage READ statusMessage NOTIFY statusMessageChanged)
    Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY errorMessageChanged)
    Q_PROPERTY(int count READ count NOTIFY countChanged)

public:
    enum Roles {
        NameRole = Qt::UserRole + 1,
        SummaryRole,
        PackageIdRole,
        VersionRole,
        ArchitectureRole,
        InstalledRole,
        InitialsRole
    };
    Q_ENUM(Roles)

    explicit SoftwareCatalogModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    bool loading() const;
    bool backendAvailable() const;
    QString statusMessage() const;
    QString errorMessage() const;
    int count() const;

    Q_INVOKABLE void refresh();
    Q_INVOKABLE void search(const QString &term);
    Q_INVOKABLE void setViewMode(const QString &mode);

signals:
    void loadingChanged();
    void backendAvailableChanged();
    void statusMessageChanged();
    void errorMessageChanged();
    void countChanged();

private:
    struct PackageEntry {
        QString packageId;
        QString name;
        QString summary;
        QString version;
        QString architecture;
        QString initials;
        bool installed = false;
    };

    void runQuery();
    void setLoading(bool value);
    void setBackendAvailable(bool value);
    void setStatusMessage(const QString &value);
    void setErrorMessage(const QString &value);
    void appendPackage(uint info, const QString &packageId, const QString &summary);
    void sortEntries();

    QVector<PackageEntry> m_entries;
    QPointer<PackageKit::Transaction> m_activeTransaction;
    QString m_searchTerm;
    QString m_viewMode = QStringLiteral("all");
    QString m_statusMessage = QStringLiteral("Connecting to Debian's software catalogue…");
    QString m_errorMessage;
    bool m_loading = false;
    bool m_backendAvailable = false;
    quint64 m_requestSerial = 0;
};
