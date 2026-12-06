#include "PhysicsThread.h"

PhysicsThread::PhysicsThread(std::function<void(float)> onTick, float fps)
    : onTick_(std::move(onTick)), dt_(1.f / fps) {}

PhysicsThread::~PhysicsThread()
{
    stop();
}

void PhysicsThread::start()
{
    if (running_.exchange(true))
        return; // уже запущен
    ticks_ = 0;
    th_ = std::thread(&PhysicsThread::loop, this);
}

void PhysicsThread::stop()
{
    running_ = false;
    if (th_.joinable())
        th_.join();
}

void PhysicsThread::loop()
{
    using clock = std::chrono::steady_clock;
    auto next = clock::now();

    while (running_)
    {
        if (onTick_)
            onTick_(dt_);
        ticks_++;

        next += std::chrono::milliseconds(static_cast<int>(dt_ * 1000.f));

        // sleep_until защищает от накопления дрейфа,
        // если tick() иногда занимает чуть больше времени.
        std::this_thread::sleep_until(next);
    }
}