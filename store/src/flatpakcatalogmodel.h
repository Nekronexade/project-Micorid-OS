#pragma once

#include <QAbstractListModel>
#include <QProcess>
#include <QString>
#include <QVector>

class FlatpakCatalogModel final : public QAbstractListModel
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
        InitialsRole,
        OriginRole
    };
    Q_ENUM(Roles)

    explicit FlatpakCatalogModel(QObject *parent = nullptr);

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
    struct AppEntry {
        QString appId;
        QString name;
        QString summary;
        QString branch;
        QString architecture;
        QString origin;
        QString initials;
        bool installed = false;
    };

    void runQuery();
    void startCommand(const QStringList &arguments, bool installedPhase);
    void readCommandOutput(bool installedPhase);
    void finishQuery();
    void rebuildVisibleEntries();
    void setLoading(bool value);
    void setBackendAvailable(bool value);
    void setStatusMessage(const QString &value);
    void setErrorMessage(const QString &value);

    QProcess m_process;
    QVector<AppEntry> m_remoteEntries;
    QVector<AppEntry> m_installedEntries;
    QVector<AppEntry> m_entries;
    QString m_searchTerm;
    QString m_viewMode = QStringLiteral("all");
    QString m_statusMessage = QStringLiteral("Flatpak catalogue has not been loaded yet.");
    QString m_errorMessage;
    bool m_loading = false;
    bool m_backendAvailable = false;
    bool m_remoteQueryFailed = false;
    bool m_installedQueryFailed = false;
    bool m_hasLoadedCatalogue = false;
    quint64 m_requestSerial = 0;
};
