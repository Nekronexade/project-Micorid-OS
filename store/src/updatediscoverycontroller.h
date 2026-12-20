#pragma once

#include <QAbstractListModel>
#include <QPointer>
#include <QProcess>
#include <QString>
#include <QVector>

namespace PackageKit {
class Transaction;
}

class UpdateDiscoveryController final : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(bool loading READ loading NOTIFY loadingChanged)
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
        OriginRole,
        SourceRole
    };
    Q_ENUM(Roles)

    explicit UpdateDiscoveryController(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    bool loading() const;
    QString statusMessage() const;
    QString errorMessage() const;
    int count() const;

    Q_INVOKABLE void refresh();
    Q_INVOKABLE void search(const QString &term);

signals:
    void loadingChanged();
    void statusMessageChanged();
    void errorMessageChanged();
    void countChanged();

private:
    struct UpdateEntry {
        QString name;
        QString summary;
        QString packageId;
        QString version;
        QString architecture;
        QString initials;
        QString origin;
        QString source;
    };

    void startDebianQuery();
    void startFlatpakQuery();
    void finishDebianQuery();
    void finishFlatpakQuery(int exitCode, QProcess::ExitStatus exitStatus);
    void appendEntry(const UpdateEntry &entry);
    void rebuildVisibleEntries();
    void finishIfComplete();
    void setLoading(bool value);
    void setStatusMessage(const QString &value);
    void setErrorMessage(const QString &value);

    QVector<UpdateEntry> m_entries;
    QVector<UpdateEntry> m_allEntries;
    QPointer<PackageKit::Transaction> m_debianTransaction;
    QProcess m_flatpakProcess;
    QString m_searchTerm;
    QString m_statusMessage = QStringLiteral("Update information has not been checked yet.");
    QString m_errorMessage;
    QString m_debianError;
    QString m_flatpakError;
    bool m_loading = false;
    bool m_debianDone = true;
    bool m_flatpakDone = true;
    quint64 m_requestSerial = 0;
};
