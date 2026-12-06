#pragma once
#include <thread>
#include <atomic>
#include <functional>
#include <chrono>

// Поток физики: вызывает onTick(dt) с заданной частотой (Лаба №9)
class PhysicsThread
{
public:
    explicit PhysicsThread(std::function<void(float)> onTick, float fps = 60.f);
    ~PhysicsThread();

    // Не копируется и не перемещается (внутри std::thread)
    PhysicsThread(const PhysicsThread &) = delete;
    PhysicsThread &operator=(const PhysicsThread &) = delete;

    void start();
    void stop();
    bool running() const { return running_; }

    // Сколько тиков уже сделано (для отладки / CI)
    unsigned long ticks() const { return ticks_; }

private:
    void loop();

    std::function<void(float)> onTick_;
    std::thread th_;
    std::atomic<bool> running_{false};
    std::atomic<unsigned long> ticks_{0};
    float dt_;
};