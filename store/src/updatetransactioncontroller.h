#pragma once

#include <QObject>
#include <QPointer>
#include <QProcess>
#include <QString>

namespace PackageKit {
class Transaction;
}

class UpdateTransactionController final : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged)
    Q_PROPERTY(bool canCancel READ canCancel NOTIFY canCancelChanged)
    Q_PROPERTY(int progress READ progress NOTIFY progressChanged)
    Q_PROPERTY(QString statusMessage READ statusMessage NOTIFY statusMessageChanged)
    Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY errorMessageChanged)

public:
    explicit UpdateTransactionController(QObject *parent = nullptr);

    bool busy() const;
    bool canCancel() const;
    int progress() const;
    QString statusMessage() const;
    QString errorMessage() const;

    Q_INVOKABLE void updateDebianPackage(const QString &packageId);
    Q_INVOKABLE void updateFlatpakApp(const QString &ref);
    Q_INVOKABLE void cancel();

signals:
    void busyChanged();
    void canCancelChanged();
    void progressChanged();
    void statusMessageChanged();
    void errorMessageChanged();
    void operationFinished(bool success);

private:
    void startDebianTransaction(PackageKit::Transaction *transaction);
    void startFlatpakProcess(const QString &ref);
    void setBusy(bool value);
    void setCanCancel(bool value);
    void setProgress(int value);
    void setStatusMessage(const QString &value);
    void setErrorMessage(const QString &value);
    bool validPackageId(const QString &packageId) const;
    bool validFlatpakRef(const QString &ref) const;

    QPointer<PackageKit::Transaction> m_transaction;
    QProcess m_flatpakProcess;
    QString m_flatpakErrorOutput;
    bool m_busy = false;
    bool m_canCancel = false;
    int m_progress = -1;
    QString m_statusMessage;
    QString m_errorMessage;
};
