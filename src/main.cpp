#include <iostream>
#include <string>
#include <memory>
#include <thread>
#include <chrono>
#include <atomic>

#include "game/Tank.h"
#include "game/Bullet.h"
#include "game/Repository.h"
#include "game/TaskManager.h"
#include "game/Match.h"
#include "threads/PhysicsThread.h"

// Демонстрация классов (Этап 2)
static void demoClasses()
{
    Tank t1(1, "Player1", 100.f, 100.f);
    t1[SLOT_ROCKET] = 5;
    std::cout << "t1 rockets: " << t1[SLOT_ROCKET] << "\n";
    std::cout << "t1 hpMax: " << t1.hpMax() << "\n";

    t1.right = true;
    t1.update(0.1f);
    std::cout << "t1 x after move: " << t1.x << "\n";

    Repository<Bullet> bullets;
    bullets.add(std::make_shared<Bullet>(t1.x, t1.y, 1.f, 0.f, 1));
    std::cout << "bullets: " << bullets.size() << "\n";
}

// Демонстрация TaskManager (Этап 3)
static void demoTasks()
{
    TaskManager tm;
    tm.addTask("a", "p1", [] {});
    tm.addTask("b", "p1", [] {});
    tm.addTask("c", "p2", [] {});
    std::cout << "pending: " << tm.pending() << "\n";
    tm.runAll();
    std::cout << "completed: " << tm.completedCount()
              << " / " << tm.totalCount()
              << " (" << tm.completionPercent() << "%)\n";
    tm.reset();
}

// Демонстрация Match (Этап 4): ручной tick
static void demoMatch()
{
    Match m("Player1", "Player2");
    m.start();

    std::cout << "\n--- Match simulation (manual tick, 1 sec) ---\n";

    auto t1 = m.tank(1);
    auto t2 = m.tank(2);
    t1->x = 300.f;
    t1->y = 300.f;
    t1->angle = 0.f;
    t1->shoot = true;
    t2->x = 500.f;
    t2->y = 300.f;
    t2->angle = 180.f;
    t2->shoot = true;

    for (int frame = 0; frame < 60; ++frame)
    {
        m.tick(1.f / 60.f);
    }
    m.stop();

    std::cout << "after 60 manual ticks: score "
              << m.score(1) << ":" << m.score(2)
              << ", bullets=" << m.bullets().size() << "\n";
}

// Демонстрация PhysicsThread (Этап 5, Лаба №9)
static void demoPhysics()
{
    std::cout << "\n--- Physics thread (3 sec) ---\n";

    // Счётчик тиков из другого потока — атомарный
    std::atomic<int> tickCount{0};

    PhysicsThread phys([&tickCount](float /*dt*/)
                       {
                           tickCount++;
                           // Имитируем работу физики
                       },
                       60.f);

    phys.start();

    // Главный поток спит 3 секунды и читает счётчик
    for (int i = 0; i < 3; ++i)
    {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        std::cout << "sec " << (i + 1)
                  << ": ticks=" << tickCount.load()
                  << " (phys.ticks=" << phys.ticks() << ")\n";
    }

    phys.stop();
    std::cout << "physics thread stopped, total ticks=" << phys.ticks() << "\n";
}

// Многопоточный матч: Match + PhysicsThread
static void demoMatchWithThread()
{
    std::cout << "\n--- Multithreaded match (2 sec) ---\n";

    Match m("Player1", "Player2");
    m.start();

    auto t1 = m.tank(1);
    auto t2 = m.tank(2);
    t1->x = 300.f;
    t1->y = 300.f;
    t1->angle = 0.f;
    t1->shoot = true;
    t2->x = 500.f;
    t2->y = 300.f;
    t2->angle = 180.f;
    t2->shoot = true;

    // Физика тикает в фоне
    PhysicsThread phys([&m](float dt)
                       { m.tick(dt); }, 60.f);
    phys.start();

    // Главный поток читает состояние раз в секунду
    for (int i = 0; i < 2; ++i)
    {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        auto a = m.tank(1);
        auto b = m.tank(2);
        std::cout << "sec " << (i + 1)
                  << ": t1 hp=" << a->hp
                  << ", t2 hp=" << b->hp
                  << ", score " << m.score(1) << ":" << m.score(2)
                  << ", ticks=" << phys.ticks() << "\n";
    }

    phys.stop();
    m.stop();
    std::cout << "final score: " << m.score(1) << ":" << m.score(2) << "\n";
}

int main(int argc, char **argv)
{
    if (argc > 1 && std::string(argv[1]) == "--smoke-test")
    {
        demoClasses();
        demoTasks();
        demoMatch();
        demoPhysics();
        demoMatchWithThread();
        std::cout << "smoke ok\n";
        return 0;
    }

    std::cout << "Tanks2D v0.5 (threads)\n";
    demoClasses();
    demoTasks();
    demoMatch();
    demoPhysics();
    demoMatchWithThread();
    return 0;
}