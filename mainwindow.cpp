#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , stopwatch(new Stopwatch(this))
{
    ui->setupUi(this);

    ui->startStopButton->setText("Старт");
    ui->clearButton->setText("Очистить");
    ui->lapButton->setText("Круг");
    ui->lapButton->setEnabled(false);

    ui->timeLabel->setText("00:00.0");
    ui->timeLabel->setStyleSheet("font-size: 24px; font-weight: bold;");

    ui->lapsBrowser->setPlainText("");


    QVBoxLayout *mainLayout = new QVBoxLayout();

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(ui->startStopButton);
    buttonLayout->addWidget(ui->clearButton);
    buttonLayout->addWidget(ui->lapButton);

    mainLayout->addWidget(ui->timeLabel);
    mainLayout->addLayout(buttonLayout);
    mainLayout->addWidget(ui->lapsBrowser);

    ui->centralwidget->setLayout(mainLayout);

    connect(ui->startStopButton, &QPushButton::clicked, this, &MainWindow::onStartStopClicked);
    connect(ui->clearButton, &QPushButton::clicked, this, &MainWindow::onClearClicked);
    connect(ui->lapButton, &QPushButton::clicked, this, &MainWindow::onLapClicked);

    connect(stopwatch, &Stopwatch::timeUpdated, this, &MainWindow::onTimeUpdated);
    connect(stopwatch, &Stopwatch::lapAdded, this, &MainWindow::onLapAdded);
    connect(stopwatch, &Stopwatch::stateChanged, this, &MainWindow::onStateChanged);

    setWindowTitle("Секундомер");
    resize(400, 300);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onStartStopClicked()
{
    if (stopwatch->isRunning()) {
        stopwatch->stop();
    } else {
        stopwatch->start();
    }
}

void MainWindow::onClearClicked()
{
    stopwatch->reset();
    ui->lapsBrowser->clear();
}

void MainWindow::onLapClicked()
{
    if (stopwatch->isRunning()) {
        stopwatch->lap();
    }
}

void MainWindow::onTimeUpdated(int milliseconds)
{
    ui->timeLabel->setText(formatTime(milliseconds));
}

void MainWindow::onLapAdded(int lapNumber, int lapTime)
{
    double lapTimeSeconds = lapTime / 1000.0;

    QString lapText = QString("Круг %1, время: %2 сек")
                          .arg(lapNumber)
                          .arg(lapTimeSeconds, 0, 'f', 1);

    ui->lapsBrowser->append(lapText);
}

void MainWindow::onStateChanged(bool isRunning)
{
    updateButtonStates();
}

QString MainWindow::formatTime(int milliseconds)
{
    int totalSeconds = milliseconds / 1000;
    int minutes = totalSeconds / 60;
    int seconds = totalSeconds % 60;
    int tenths = (milliseconds % 1000) / 100;

    return QString("%1:%2.%3")
               .arg(minutes, 2, 10, QChar('0'))
               .arg(seconds, 2, 10, QChar('0'))
               .arg(tenths);
}

void MainWindow::updateButtonStates()
{
    bool isRunning = stopwatch->isRunning();

    ui->startStopButton->setText(isRunning ? "Стоп" : "Старт");

    ui->lapButton->setEnabled(isRunning);
}
