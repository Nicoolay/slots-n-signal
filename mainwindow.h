#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "stopwatch.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onStartStopClicked();
    void onClearClicked();
    void onLapClicked();

    void onTimeUpdated(int milliseconds);
    void onLapAdded(int lapNumber, int lapTime);
    void onStateChanged(bool isRunning);

private:
    Ui::MainWindow *ui;
    Stopwatch *stopwatch;

    QString formatTime(int milliseconds);
    void updateButtonStates();
};

#endif // MAINWINDOW_H
