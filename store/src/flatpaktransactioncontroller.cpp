#include "flatpaktransactioncontroller.h"

#include <QRegularExpression>
#include <QStandardPaths>

namespace {
const QRegularExpression remoteNamePattern(QStringLiteral("^[A-Za-z0-9][A-Za-z0-9_.-]*$"));
const QRegularExpression appIdPattern(QStringLiteral("^[A-Za-z0-9][A-Za-z0-9_-]*(\\.[A-Za-z0-9][A-Za-z0-9_-]*)+$"));
}

FlatpakTransactionController::FlatpakTransactionController(QObject *parent)
    : QObject(parent)
{
    m_process.setProcessChannelMode(QProcess::SeparateChannels);
    connect(&m_process, &QProcess::readyReadStandardOutput, this, [this]() {
        const QString output = QString::fromLocal8Bit(m_process.readAllStandardOutput()).trimmed();
        if (!output.isEmpty()) setStatusMessage(output.split(QLatin1Char('\n')).last().left(240));
    });
    connect(&m_process, &QProcess::readyReadStandardError, this, [this]() {
        const QString output = QString::fromLocal8Bit(m_process.readAllStandardError()).trimmed();
        if (!output.isEmpty()) {
            m_errorOutput += output + QLatin1Char('\n');
            if (m_errorOutput.size() > 8192) m_errorOutput = m_errorOutput.right(8192);
            setStatusMessage(output.split(QLatin1Char('\n')).last().left(240));
        }
    });
    connect(&m_process, qOverload<int, QProcess::ExitStatus>(&QProcess::finished),
            this, [this](int exitCode, QProcess::ExitStatus exitStatus) {
        const bool success = exitStatus == QProcess::NormalExit && exitCode == 0;
        const QString details = (m_errorOutput + QString::fromLocal8Bit(m_process.readAllStandardError())).trimmed();
        m_errorOutput.clear();
        setBusy(false);
        setCanCancel(false);
        if (success) {
            setErrorMessage({});
            setStatusMessage(QStringLiteral("Flatpak operation completed successfully."));
        } else if (exitStatus == QProcess::CrashExit) {
            setErrorMessage(QStringLiteral("The Flatpak process stopped unexpectedly."));
            setStatusMessage(QStringLiteral("Flatpak operation did not complete."));
        } else if (exitCode != 0) {
            setErrorMessage(details.isEmpty()
                ? QStringLiteral("Flatpak could not complete the operation. Check the selected remote and try again.")
                : details.right(1200));
            setStatusMessage(QStringLiteral("Flatpak operation did not complete."));
        } else {
            setStatusMessage(QStringLiteral("Flatpak operation stopped."));
        }
        emit operationFinished(success);
    });
    connect(&m_process, &QProcess::errorOccurred, this, [this](QProcess::ProcessError error) {
        if (error != QProcess::FailedToStart) return;
        setBusy(false);
        setCanCancel(false);
        setErrorMessage(QStringLiteral("Flatpak could not be started. Check that Flatpak is installed."));
        setStatusMessage(QStringLiteral("No changes were made."));
        emit operationFinished(false);
    });
}

bool FlatpakTransactionController::busy() const { return m_busy; }
bool FlatpakTransactionController::canCancel() const { return m_canCancel; }
QString FlatpakTransactionController::statusMessage() const { return m_statusMessage; }
QString FlatpakTransactionController::errorMessage() const { return m_errorMessage; }

void FlatpakTransactionController::installForCurrentUser(const QString &remote, const QString &appId)
{
    if (m_busy) return;
    const QString cleanRemote = remote.trimmed();
    const QString cleanId = appId.trimmed();
    if (!remoteNamePattern.match(cleanRemote).hasMatch()
        || !appIdPattern.match(cleanId).hasMatch()) {
        setErrorMessage(QStringLiteral("This Flatpak entry is incomplete. Refresh the catalogue and try again."));
        return;
    }
    const QString executable = QStandardPaths::findExecutable(QStringLiteral("flatpak"));
    if (executable.isEmpty()) {
        setErrorMessage(QStringLiteral("Flatpak is not installed."));
        return;
    }
    m_process.setProgram(executable);
    start({QStringLiteral("install"), QStringLiteral("--user"), QStringLiteral("--noninteractive"),
           QStringLiteral("--assumeyes"), cleanRemote, cleanId}, QStringLiteral("Preparing per-user Flatpak installation…"));
}

void FlatpakTransactionController::removeForCurrentUser(const QString &appId)
{
    if (m_busy) return;
    const QString cleanId = appId.trimmed();
    if (!appIdPattern.match(cleanId).hasMatch()) {
        setErrorMessage(QStringLiteral("This Flatpak entry is incomplete. Refresh the catalogue and try again."));
        return;
    }
    const QString executable = QStandardPaths::findExecutable(QStringLiteral("flatpak"));
    if (executable.isEmpty()) {
        setErrorMessage(QStringLiteral("Flatpak is not installed."));
        return;
    }
    m_process.setProgram(executable);
    start({QStringLiteral("uninstall"), QStringLiteral("--user"), QStringLiteral("--noninteractive"),
           QStringLiteral("--assumeyes"), cleanId}, QStringLiteral("Preparing per-user Flatpak removal…"));
}

void FlatpakTransactionController::start(const QStringList &arguments, const QString &status)
{
    m_errorOutput.clear();
    setErrorMessage({});
    setStatusMessage(status);
    setBusy(true);
    setCanCancel(true);
    m_process.setArguments(arguments);
    m_process.start();
}

void FlatpakTransactionController::cancel()
{
    if (!m_busy || !m_canCancel) return;
    setStatusMessage(QStringLiteral("Requesting cancellation…"));
    m_process.terminate();
}

void FlatpakTransactionController::setBusy(bool value)
{
    if (m_busy == value) return;
    m_busy = value;
    emit busyChanged();
}
void FlatpakTransactionController::setCanCancel(bool value)
{
    if (m_canCancel == value) return;
    m_canCancel = value;
    emit canCancelChanged();
}
void FlatpakTransactionController::setStatusMessage(const QString &value)
{
    if (m_statusMessage == value) return;
    m_statusMessage = value;
    emit statusMessageChanged();
}
void FlatpakTransactionController::setErrorMessage(const QString &value)
{
    if (m_errorMessage == value) return;
    m_errorMessage = value;
    emit errorMessageChanged();
}
