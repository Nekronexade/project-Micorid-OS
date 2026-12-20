#pragma once

#include <QObject>
#include <QPointer>
#include <QString>

namespace PackageKit {
class Transaction;
}

class SoftwareTransactionController final : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged)
    Q_PROPERTY(bool canCancel READ canCancel NOTIFY canCancelChanged)
    Q_PROPERTY(int progress READ progress NOTIFY progressChanged)
    Q_PROPERTY(QString statusMessage READ statusMessage NOTIFY statusMessageChanged)
    Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY errorMessageChanged)
    Q_PROPERTY(QString operationName READ operationName NOTIFY operationNameChanged)

public:
    explicit SoftwareTransactionController(QObject *parent = nullptr);

    bool busy() const;
    bool canCancel() const;
    int progress() const;
    QString statusMessage() const;
    QString errorMessage() const;
    QString operationName() const;

    Q_INVOKABLE void installDebianPackage(const QString &packageId);
    Q_INVOKABLE void removeDebianPackage(const QString &packageId);
    Q_INVOKABLE void cancel();

signals:
    void busyChanged();
    void canCancelChanged();
    void progressChanged();
    void statusMessageChanged();
    void errorMessageChanged();
    void operationNameChanged();
    void operationFinished(bool success);

private:
    void startTransaction(PackageKit::Transaction *transaction, const QString &operation);
    void setBusy(bool value);
    void setCanCancel(bool value);
    void setProgress(int value);
    void setStatusMessage(const QString &value);
    void setErrorMessage(const QString &value);
    void setOperationName(const QString &value);
    bool validPackageId(const QString &packageId) const;

    QPointer<PackageKit::Transaction> m_transaction;
    bool m_busy = false;
    bool m_canCancel = false;
    int m_progress = -1;
    QString m_statusMessage;
    QString m_errorMessage;
    QString m_operationName;
};
