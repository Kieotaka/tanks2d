#include <iostream>
#include <string>
#include <memory>
#include <thread>
#include <chrono>

#include "game/Tank.h"
#include "game/Bullet.h"
#include "game/Repository.h"
#include "game/TaskManager.h"
#include "game/Match.h"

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

// Демонстрация Match (Этап 4): консольная симуляция
static void demoMatch()
{
    Match m("Player1", "Player2");
    m.start();

    std::cout << "\n--- Match simulation (3 sec) ---\n";

    // Player1 едет вправо и стреляет
    auto t1 = m.tank(1);
    t1->right = true;
    t1->shoot = true;

    // Player2 стоит и стреляет влево
    auto t2 = m.tank(2);
    t2->left = true;
    t2->shoot = true;

    // Симулируем ~3 секунды с шагом 1/60
    for (int frame = 0; frame < 180; ++frame)
    {
        m.tick(1.f / 60.f);

        // Каждые 30 кадров печатаем состояние
        if (frame % 30 == 0)
        {
            auto a = m.tank(1);
            auto b = m.tank(2);
            std::cout << "frame " << frame
                      << " | t1 hp=" << a->hp << " x=" << a->x
                      << " | t2 hp=" << b->hp << " x=" << b->x
                      << " | score " << m.score(1) << ":" << m.score(2)
                      << " | bullets=" << m.bullets().size()
                      << "\n";
        }
        // Небольшая пауза, чтобы визуально было видно (в реальной игре не нужно)
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }

    m.stop();
    std::cout << "--- Match finished ---\n";
    std::cout << "final score: " << m.score(1) << " : " << m.score(2) << "\n";
    std::cout << "duration: " << m.durationSec() << " sec\n";
    std::cout << "tasks: " << m.tasks().completedCount()
              << " / " << m.tasks().totalCount() << "\n";
}

int main(int argc, char **argv)
{
    if (argc > 1 && std::string(argv[1]) == "--smoke-test")
    {
        demoClasses();
        demoTasks();
        demoMatch();
        std::cout << "smoke ok\n";
        return 0;
    }

    std::cout << "Tanks2D v0.4 (match)\n";
    demoClasses();
    demoTasks();
    demoMatch();
    return 0;
}