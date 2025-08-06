#ifndef STOPWATCH_H
#define STOPWATCH_H

#include <QObject>
#include <QTimer>
#include <QElapsedTimer>

class Stopwatch : public QObject
{
    Q_OBJECT

public:
    explicit Stopwatch(QObject *parent = nullptr);

    void start();
    void stop();
    void reset();
    void lap();

    bool isRunning() const;
    int getCurrentTime() const;
    int getLapCount() const;
    int getLastLapTime() const;

signals:
    void timeUpdated(int milliseconds);
    void lapAdded(int lapNumber, int lapTime);
    void stateChanged(bool isRunning);

private slots:
    void updateTime();

private:
    QTimer *timer;
    QElapsedTimer elapsedTimer;

    qint64 totalElapsed;
    qint64 lastLapTime;
    qint64 currentLapStart;
    int lapCount;
    bool running;
};

#endif // STOPWATCH_H
