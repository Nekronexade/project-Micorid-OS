#include "softwaretransactioncontroller.h"

#include <PackageKit/Daemon>
#include <PackageKit/Transaction>

SoftwareTransactionController::SoftwareTransactionController(QObject *parent)
    : QObject(parent)
{
}

bool SoftwareTransactionController::busy() const { return m_busy; }
bool SoftwareTransactionController::canCancel() const { return m_canCancel; }
int SoftwareTransactionController::progress() const { return m_progress; }
QString SoftwareTransactionController::statusMessage() const { return m_statusMessage; }
QString SoftwareTransactionController::errorMessage() const { return m_errorMessage; }
QString SoftwareTransactionController::operationName() const { return m_operationName; }

bool SoftwareTransactionController::validPackageId(const QString &packageId) const
{
    const QStringList fields = packageId.split(QLatin1Char(';'));
    return fields.size() == 4
        && !fields.at(0).trimmed().isEmpty()
        && !fields.at(1).trimmed().isEmpty()
        && !fields.at(2).trimmed().isEmpty();
}

void SoftwareTransactionController::installDebianPackage(const QString &packageId)
{
    if (m_busy) return;
    if (!validPackageId(packageId)) {
        setErrorMessage(QStringLiteral("This Debian package entry is incomplete. Refresh the catalogue and try again."));
        return;
    }
    if (!PackageKit::Daemon::isRunning()) {
        setErrorMessage(QStringLiteral("The Debian software service is not running. Check that PackageKit is installed and try again."));
        return;
    }

    setErrorMessage({});
    startTransaction(PackageKit::Daemon::installPackage(packageId), QStringLiteral("Installing"));
}

void SoftwareTransactionController::removeDebianPackage(const QString &packageId)
{
    if (m_busy) return;
    if (!validPackageId(packageId)) {
        setErrorMessage(QStringLiteral("This Debian package entry is incomplete. Refresh the catalogue and try again."));
        return;
    }
    if (!PackageKit::Daemon::isRunning()) {
        setErrorMessage(QStringLiteral("The Debian software service is not running. Check that PackageKit is installed and try again."));
        return;
    }

    setErrorMessage({});
    // Do not permit dependency removal or automatic cleanup in this first
    // transaction milestone. The user can review a broader removal separately.
    startTransaction(PackageKit::Daemon::removePackage(packageId, false, false),
                     QStringLiteral("Removing"));
}

void SoftwareTransactionController::startTransaction(PackageKit::Transaction *transaction,
                                                       const QString &operation)
{
    if (!transaction) {
        setErrorMessage(QStringLiteral("The package service could not start this operation."));
        setStatusMessage(QStringLiteral("No changes were made."));
        emit operationFinished(false);
        return;
    }

    m_transaction = transaction;
    setOperationName(operation);
    setBusy(true);
    setCanCancel(transaction->allowCancel());
    setProgress(-1);
    setStatusMessage(operation + QStringLiteral(" application…"));

    connect(transaction, &PackageKit::Transaction::allowCancelChanged,
            this, [this, transaction]() {
                if (m_transaction == transaction) {
                    setCanCancel(transaction->allowCancel());
                }
            });
    connect(transaction, &PackageKit::Transaction::percentageChanged,
            this, [this, transaction]() {
                if (m_transaction != transaction) return;
                const uint value = transaction->percentage();
                setProgress(value <= 100 ? static_cast<int>(value) : -1);
            });
    connect(transaction, &PackageKit::Transaction::statusChanged,
            this, [this, transaction]() {
                if (m_transaction != transaction) return;
                switch (transaction->status()) {
                case PackageKit::Transaction::StatusWaitingForAuth:
                    setStatusMessage(QStringLiteral("Waiting for system permission…"));
                    break;
                case PackageKit::Transaction::StatusDownload:
                    setStatusMessage(QStringLiteral("Downloading application files…"));
                    break;
                case PackageKit::Transaction::StatusInstall:
                    setStatusMessage(QStringLiteral("Installing application…"));
                    break;
                case PackageKit::Transaction::StatusRemove:
                    setStatusMessage(QStringLiteral("Removing application…"));
                    break;
                case PackageKit::Transaction::StatusWaitingForLock:
                    setStatusMessage(QStringLiteral("Waiting for the package manager…"));
                    break;
                default:
                    break;
                }
            });
    connect(transaction, &PackageKit::Transaction::errorCode,
            this, [this, transaction](PackageKit::Transaction::Error, const QString &details) {
                if (m_transaction != transaction) return;
                const QString cleaned = details.trimmed();
                setErrorMessage(cleaned.isEmpty()
                    ? QStringLiteral("The package manager reported an error. No successful completion was reported.")
                    : cleaned);
            });
    connect(transaction, &PackageKit::Transaction::finished,
            this, [this, transaction](PackageKit::Transaction::Exit result, uint) {
                if (m_transaction != transaction) return;
                const bool success = result == PackageKit::Transaction::ExitSuccess;
                m_transaction.clear();
                setBusy(false);
                setCanCancel(false);
                setProgress(success ? 100 : -1);
                if (success) {
                    setErrorMessage({});
                    setStatusMessage(m_operationName + QStringLiteral(" completed successfully."));
                } else if (result == PackageKit::Transaction::ExitCancelled) {
                    setStatusMessage(QStringLiteral("Operation cancelled. The package manager has stopped the request."));
                } else {
                    if (m_errorMessage.isEmpty()) {
                        setErrorMessage(QStringLiteral("The package manager could not complete this operation. Check the system package service and try again."));
                    }
                    setStatusMessage(QStringLiteral("The operation did not complete."));
                }
                emit operationFinished(success);
            });
}

void SoftwareTransactionController::cancel()
{
    if (m_transaction && m_canCancel) {
        setStatusMessage(QStringLiteral("Requesting cancellation…"));
        m_transaction->cancel();
    }
}

void SoftwareTransactionController::setBusy(bool value)
{
    if (m_busy == value) return;
    m_busy = value;
    emit busyChanged();
}

void SoftwareTransactionController::setCanCancel(bool value)
{
    if (m_canCancel == value) return;
    m_canCancel = value;
    emit canCancelChanged();
}

void SoftwareTransactionController::setProgress(int value)
{
    if (m_progress == value) return;
    m_progress = value;
    emit progressChanged();
}

void SoftwareTransactionController::setStatusMessage(const QString &value)
{
    if (m_statusMessage == value) return;
    m_statusMessage = value;
    emit statusMessageChanged();
}

void SoftwareTransactionController::setErrorMessage(const QString &value)
{
    if (m_errorMessage == value) return;
    m_errorMessage = value;
    emit errorMessageChanged();
}

void SoftwareTransactionController::setOperationName(const QString &value)
{
    if (m_operationName == value) return;
    m_operationName = value;
    emit operationNameChanged();
}
