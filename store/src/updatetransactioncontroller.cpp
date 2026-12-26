#include "updatetransactioncontroller.h"

#include <PackageKit/Daemon>
#include <PackageKit/Transaction>

#include <QRegularExpression>
#include <QStandardPaths>
#include <QStringList>

UpdateTransactionController::UpdateTransactionController(QObject *parent)
    : QObject(parent)
{
    m_flatpakProcess.setProcessChannelMode(QProcess::SeparateChannels);
    connect(&m_flatpakProcess, &QProcess::readyReadStandardOutput, this, [this]() {
        const QString output = QString::fromLocal8Bit(m_flatpakProcess.readAllStandardOutput()).trimmed();
        if (!output.isEmpty())
            setStatusMessage(output.split(QLatin1Char('\n')).last().left(240));
    });
    connect(&m_flatpakProcess, &QProcess::readyReadStandardError, this, [this]() {
        const QString output = QString::fromLocal8Bit(m_flatpakProcess.readAllStandardError()).trimmed();
        if (!output.isEmpty()) {
            m_flatpakErrorOutput += output + QLatin1Char('\n');
            setStatusMessage(output.split(QLatin1Char('\n')).last().left(240));
        }
    });
    connect(&m_flatpakProcess, qOverload<int, QProcess::ExitStatus>(&QProcess::finished),
            this, [this](int exitCode, QProcess::ExitStatus exitStatus) {
        const QString details = (m_flatpakErrorOutput + QString::fromLocal8Bit(m_flatpakProcess.readAllStandardError())).trimmed();
        m_flatpakErrorOutput.clear();
        const bool success = exitStatus == QProcess::NormalExit && exitCode == 0;
        setBusy(false);
        setCanCancel(false);
        setProgress(success ? 100 : -1);
        if (success) {
            setErrorMessage({});
            setStatusMessage(QStringLiteral("Flatpak application update completed successfully."));
        } else if (exitStatus == QProcess::CrashExit) {
            setErrorMessage(QStringLiteral("The Flatpak update process stopped unexpectedly."));
            setStatusMessage(QStringLiteral("The update did not complete."));
        } else if (exitCode != 0) {
            setErrorMessage(details.isEmpty()
                ? QStringLiteral("Flatpak could not complete this update. Check the configured user software source and try again.")
                : details.left(1200));
            setStatusMessage(QStringLiteral("The update did not complete."));
        } else {
            setStatusMessage(QStringLiteral("The update process stopped."));
        }
        emit operationFinished(success);
    });
    connect(&m_flatpakProcess, &QProcess::errorOccurred, this,
            [this](QProcess::ProcessError error) {
        if (error != QProcess::FailedToStart)
            return;
        setBusy(false);
        setCanCancel(false);
        setErrorMessage(QStringLiteral("Flatpak could not be started. Check that Flatpak is installed."));
        setStatusMessage(QStringLiteral("No update was started."));
        emit operationFinished(false);
    });
}

bool UpdateTransactionController::busy() const { return m_busy; }
bool UpdateTransactionController::canCancel() const { return m_canCancel; }
int UpdateTransactionController::progress() const { return m_progress; }
QString UpdateTransactionController::statusMessage() const { return m_statusMessage; }
QString UpdateTransactionController::errorMessage() const { return m_errorMessage; }

bool UpdateTransactionController::validPackageId(const QString &packageId) const
{
    const QStringList fields = packageId.split(QLatin1Char(';'));
    return fields.size() == 4
        && !fields.at(0).trimmed().isEmpty()
        && !fields.at(1).trimmed().isEmpty()
        && !fields.at(2).trimmed().isEmpty();
}

bool UpdateTransactionController::validFlatpakRef(const QString &ref) const
{
    static const QRegularExpression pattern(
        QStringLiteral("^app/[A-Za-z0-9._-]+/[A-Za-z0-9_-]+/[A-Za-z0-9._+-]+$"));
    return pattern.match(ref.trimmed()).hasMatch();
}

void UpdateTransactionController::updateDebianPackage(const QString &packageId)
{
    if (m_busy)
        return;
    if (!validPackageId(packageId)) {
        setErrorMessage(QStringLiteral("This Debian update entry is incomplete. Refresh the Updates page and try again."));
        return;
    }
    if (!PackageKit::Daemon::isRunning()) {
        setErrorMessage(QStringLiteral("The Debian software service is not running. Check PackageKit and try again."));
        return;
    }
    setErrorMessage({});
    setStatusMessage(QStringLiteral("Preparing Debian package update…"));
    startDebianTransaction(PackageKit::Daemon::updatePackage(packageId));
}

void UpdateTransactionController::updateFlatpakApp(const QString &ref)
{
    if (m_busy)
        return;
    const QString cleanRef = ref.trimmed();
    if (!validFlatpakRef(cleanRef)) {
        setErrorMessage(QStringLiteral("This Flatpak update entry does not contain a complete application reference. Refresh the Updates page and try again."));
        return;
    }
    const QString executable = QStandardPaths::findExecutable(QStringLiteral("flatpak"));
    if (executable.isEmpty()) {
        setErrorMessage(QStringLiteral("Flatpak is not installed."));
        return;
    }
    setErrorMessage({});
    setProgress(-1);
    setStatusMessage(QStringLiteral("Preparing current-user Flatpak update…"));
    setBusy(true);
    setCanCancel(true);
    m_flatpakErrorOutput.clear();
    m_flatpakProcess.setProgram(executable);
    m_flatpakProcess.setArguments({
        QStringLiteral("update"),
        QStringLiteral("--user"),
        QStringLiteral("--noninteractive"),
        QStringLiteral("--assumeyes"),
        QStringLiteral("--app"),
        cleanRef
    });
    m_flatpakProcess.start();
}

void UpdateTransactionController::startDebianTransaction(PackageKit::Transaction *transaction)
{
    if (!transaction) {
        setErrorMessage(QStringLiteral("The package service could not start this update."));
        setStatusMessage(QStringLiteral("No update was started."));
        emit operationFinished(false);
        return;
    }

    m_transaction = transaction;
    setBusy(true);
    setCanCancel(transaction->allowCancel());
    setProgress(-1);
    setStatusMessage(QStringLiteral("Updating Debian package…"));

    connect(transaction, &PackageKit::Transaction::allowCancelChanged,
            this, [this, transaction]() {
        if (m_transaction == transaction)
            setCanCancel(transaction->allowCancel());
    });
    connect(transaction, &PackageKit::Transaction::percentageChanged,
            this, [this, transaction]() {
        if (m_transaction != transaction)
            return;
        const uint value = transaction->percentage();
        setProgress(value <= 100 ? static_cast<int>(value) : -1);
    });
    connect(transaction, &PackageKit::Transaction::statusChanged,
            this, [this, transaction]() {
        if (m_transaction != transaction)
            return;
        switch (transaction->status()) {
        case PackageKit::Transaction::StatusWaitingForAuth:
            setStatusMessage(QStringLiteral("Waiting for system permission…"));
            break;
        case PackageKit::Transaction::StatusDownload:
            setStatusMessage(QStringLiteral("Downloading Debian updates…"));
            break;
        case PackageKit::Transaction::StatusUpdate:
            setStatusMessage(QStringLiteral("Installing Debian updates…"));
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
        if (m_transaction != transaction)
            return;
        const QString cleaned = details.trimmed();
        setErrorMessage(cleaned.isEmpty()
            ? QStringLiteral("The package manager reported an update error.")
            : cleaned);
    });
    connect(transaction, &PackageKit::Transaction::finished,
            this, [this, transaction](PackageKit::Transaction::Exit result, uint) {
        if (m_transaction != transaction)
            return;
        const bool success = result == PackageKit::Transaction::ExitSuccess;
        m_transaction.clear();
        setBusy(false);
        setCanCancel(false);
        setProgress(success ? 100 : -1);
        if (success) {
            setErrorMessage({});
            setStatusMessage(QStringLiteral("Debian package update completed successfully."));
        } else if (result == PackageKit::Transaction::ExitCancelled) {
            setStatusMessage(QStringLiteral("Update cancelled by the user."));
        } else {
            if (m_errorMessage.isEmpty())
                setErrorMessage(QStringLiteral("The package manager could not complete this update."));
            setStatusMessage(QStringLiteral("The update did not complete."));
        }
        emit operationFinished(success);
    });
}

void UpdateTransactionController::cancel()
{
    if (!m_busy || !m_canCancel)
        return;
    setStatusMessage(QStringLiteral("Requesting cancellation…"));
    if (m_transaction)
        m_transaction->cancel();
    else if (m_flatpakProcess.state() != QProcess::NotRunning)
        m_flatpakProcess.terminate();
}

void UpdateTransactionController::setBusy(bool value)
{
    if (m_busy == value)
        return;
    m_busy = value;
    emit busyChanged();
}

void UpdateTransactionController::setCanCancel(bool value)
{
    if (m_canCancel == value)
        return;
    m_canCancel = value;
    emit canCancelChanged();
}

void UpdateTransactionController::setProgress(int value)
{
    if (m_progress == value)
        return;
    m_progress = value;
    emit progressChanged();
}

void UpdateTransactionController::setStatusMessage(const QString &value)
{
    if (m_statusMessage == value)
        return;
    m_statusMessage = value;
    emit statusMessageChanged();
}

void UpdateTransactionController::setErrorMessage(const QString &value)
{
    if (m_errorMessage == value)
        return;
    m_errorMessage = value;
    emit errorMessageChanged();
}
