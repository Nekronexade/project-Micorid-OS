#pragma once

#include <QObject>
#include <QProcess>
#include <QString>

class FlatpakTransactionController final : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged)
    Q_PROPERTY(bool canCancel READ canCancel NOTIFY canCancelChanged)
    Q_PROPERTY(QString statusMessage READ statusMessage NOTIFY statusMessageChanged)
    Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY errorMessageChanged)

public:
    explicit FlatpakTransactionController(QObject *parent = nullptr);
    bool busy() const;
    bool canCancel() const;
    QString statusMessage() const;
    QString errorMessage() const;

    Q_INVOKABLE void installForCurrentUser(const QString &remote, const QString &appId);
    Q_INVOKABLE void removeForCurrentUser(const QString &appId);
    Q_INVOKABLE void cancel();

signals:
    void busyChanged();
    void canCancelChanged();
    void statusMessageChanged();
    void errorMessageChanged();
    void operationFinished(bool success);

private:
    void start(const QStringList &arguments, const QString &status);
    void setBusy(bool value);
    void setCanCancel(bool value);
    void setStatusMessage(const QString &value);
    void setErrorMessage(const QString &value);

    QProcess m_process;
    QString m_errorOutput;
    bool m_busy = false;
    bool m_canCancel = false;
    QString m_statusMessage;
    QString m_errorMessage;
};
