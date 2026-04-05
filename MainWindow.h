#ifndef QTSINGLEINSTANCEMULTIWINDOWAPPEXAMPLE_MAINWINDOW_H
#define QTSINGLEINSTANCEMULTIWINDOWAPPEXAMPLE_MAINWINDOW_H

#include <QMainWindow>

class QLabel;
class QPushButton;
class AppController;

class MainWindow final : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(AppController* controller, QWidget* parent = nullptr);

    void refresh();

private:
    AppController* controller_ = nullptr;
    QLabel* infoLabel_ = nullptr;
    QLabel* counterLabel_ = nullptr;
};

#endif // QTSINGLEINSTANCEMULTIWINDOWAPPEXAMPLE_MAINWINDOW_H