#include "stopwatch.h"

Stopwatch::Stopwatch(QObject *parent)
    : QObject(parent)
    , timer(new QTimer(this))
    , totalElapsed(0)
    , lastLapTime(0)
    , currentLapStart(0)
    , lapCount(0)
    , running(false)
{
    timer->setInterval(100);
    connect(timer, &QTimer::timeout, this, &Stopwatch::updateTime);
}

void Stopwatch::start()
{
    if (!running) {
        running = true;
        elapsedTimer.start();
        currentLapStart = totalElapsed;
        timer->start();
        emit stateChanged(true);
    }
}

void Stopwatch::stop()
{
    if (running) {
        running = false;
        timer->stop();
        totalElapsed += elapsedTimer.elapsed();
        emit stateChanged(false);
    }
}

void Stopwatch::reset()
{
    bool wasRunning = running;

    if (running) {
        timer->stop();
        running = false;
    }

    totalElapsed = 0;
    lastLapTime = 0;
    currentLapStart = 0;
    lapCount = 0;

    emit timeUpdated(0);
    if (wasRunning) {
        emit stateChanged(false);
    }
}

void Stopwatch::lap()
{
    if (running) {
        qint64 currentTotal = totalElapsed + elapsedTimer.elapsed();
        qint64 lapTime = currentTotal - currentLapStart;

        lapCount++;
        lastLapTime = lapTime;
        currentLapStart = currentTotal;

        emit lapAdded(lapCount, static_cast<int>(lapTime));
    }
}

bool Stopwatch::isRunning() const
{
    return running;
}

int Stopwatch::getCurrentTime() const
{
    if (running) {
        return static_cast<int>(totalElapsed + elapsedTimer.elapsed());
    }
    return static_cast<int>(totalElapsed);
}

int Stopwatch::getLapCount() const
{
    return lapCount;
}

int Stopwatch::getLastLapTime() const
{
    return static_cast<int>(lastLapTime);
}

void Stopwatch::updateTime()
{
    if (running) {
        int currentTime = static_cast<int>(totalElapsed + elapsedTimer.elapsed());
        emit timeUpdated(currentTime);
    }
}
