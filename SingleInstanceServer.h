#ifndef QTSINGLEINSTANCEMULTIWINDOWAPPEXAMPLE_SINGLEINSTANCESERVER_H
#define QTSINGLEINSTANCEMULTIWINDOWAPPEXAMPLE_SINGLEINSTANCESERVER_H

#include <QObject>
#include <QLocalServer>
#include <QString>

class SingleInstanceServer final : public QObject {
    Q_OBJECT

public:
    explicit SingleInstanceServer(QString serverName, QObject* parent = nullptr);

    bool isPrimary() const noexcept;
    bool notifyPrimary(const QString& command = QStringLiteral("OPEN_WINDOW")) const;

signals:
    void requestOpenWindow();
    void requestCommand(const QString& command);

private slots:
    void onNewConnection();

private:
    void removeStaleServerIfNeeded();

    QString serverName_;
    QLocalServer server_;
    bool primary_ = false;
};

#endif // QTSINGLEINSTANCEMULTIWINDOWAPPEXAMPLE_SINGLEINSTANCESERVER_H