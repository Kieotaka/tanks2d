#pragma once
#include "Tank.h"
#include "Bullet.h"
#include "Repository.h"
#include "TaskManager.h"

#include <memory>
#include <atomic>
#include <mutex>
#include <chrono>
#include <string>

class Match
{
public:
    Match(const std::string &p1, const std::string &p2);
    ~Match();

    void start(); // инициализация: спавн танков
    void stop();  // остановить матч

    void tick(float dt); // один шаг симуляции (вызывается из цикла)

    // Спавн пули (используется внутри tick, но может вызываться извне)
    void spawnBullet(float x, float y, float dx, float dy, int owner);

    // Доступ к танку игрока (player = 1 или 2)
    std::shared_ptr<Tank> tank(int player);

    // Хранилище пуль
    Repository<Bullet> &bullets() { return bullets_; }

    // Менеджер задач матча (Лаба №4)
    TaskManager &tasks() { return tasks_; }

    // Состояние
    bool running() const { return running_; }
    int score(int player) const;
    int durationSec() const;

    // Имена игроков (нужны для записи в БД на Этапе 7)
    std::string player1Name;
    std::string player2Name;

private:
    void handleShooting();
    void handleCollisions();
    void respawn(int playerId);

    std::shared_ptr<Tank> t1_;
    std::shared_ptr<Tank> t2_;
    Repository<Bullet> bullets_;
    TaskManager tasks_;

    std::atomic<bool> running_{false};
    std::atomic<int> score1_{0};
    std::atomic<int> score2_{0};

    std::chrono::steady_clock::time_point startTime_;
    std::mutex mtx_;
};