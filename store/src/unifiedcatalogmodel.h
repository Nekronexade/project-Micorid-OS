#pragma once

#include <QAbstractListModel>
#include <QPointer>
#include <QString>
#include <QVector>

class SoftwareCatalogModel;
class FlatpakCatalogModel;

class UnifiedCatalogModel final : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(bool loading READ loading NOTIFY loadingChanged)
    Q_PROPERTY(QString statusMessage READ statusMessage NOTIFY statusMessageChanged)
    Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY errorMessageChanged)
    Q_PROPERTY(int count READ count NOTIFY countChanged)
    Q_PROPERTY(QString sourceFilter READ sourceFilter NOTIFY sourceFilterChanged)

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

    UnifiedCatalogModel(SoftwareCatalogModel *debianModel,
                        FlatpakCatalogModel *flatpakModel,
                        QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    bool loading() const;
    QString statusMessage() const;
    QString errorMessage() const;
    int count() const;
    QString sourceFilter() const;

    Q_INVOKABLE void refresh();
    Q_INVOKABLE void search(const QString &term);
    Q_INVOKABLE void setViewMode(const QString &mode);
    Q_INVOKABLE void setSourceFilter(const QString &source);

signals:
    void loadingChanged();
    void statusMessageChanged();
    void errorMessageChanged();
    void countChanged();
    void sourceFilterChanged();

private:
    struct Entry {
        QString name;
        QString summary;
        QString packageId;
        QString version;
        QString architecture;
        QString initials;
        QString origin;
        QString source;
        bool installed = false;
    };

    void rebuild();
    void connectSourceSignals();
    void setStatusMessage(const QString &message);
    void setErrorMessage(const QString &message);

    QPointer<SoftwareCatalogModel> m_debianModel;
    QPointer<FlatpakCatalogModel> m_flatpakModel;
    QVector<Entry> m_entries;
    QString m_sourceFilter = QStringLiteral("all");
    QString m_statusMessage = QStringLiteral("Loading application sources…");
    QString m_errorMessage;
};
