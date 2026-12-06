#include <iostream>
#include <string>
#include <memory>

#include "game/Tank.h"
#include "game/Bullet.h"
#include "game/Repository.h"
#include "game/TaskManager.h"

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

// Демонстрация TaskManager (Этап 3, Лаба №4)
static void demoTasks()
{
    TaskManager tm;

    // Проект "match": спавн танков
    tm.addTask("spawn-tank-1", "match", []
               { std::cout << "  [task] spawn tank 1\n"; });
    tm.addTask("spawn-tank-2", "match", []
               { std::cout << "  [task] spawn tank 2\n"; });

    // Проект "ui": обновление счёта
    tm.addTask("update-score", "ui", []
               { std::cout << "  [task] update score\n"; });

    std::cout << "pending before run: " << tm.pending() << "\n";
    tm.runAll();
    std::cout << "completed: " << tm.completedCount()
              << " / total: " << tm.totalCount()
              << " (" << tm.completionPercent() << "%)\n";

    // Каскадное удаление (Лаба №4)
    tm.addTask("never-run-1", "match", []
               { std::cout << "  [task] never 1\n"; });
    tm.addTask("never-run-2", "match", []
               { std::cout << "  [task] never 2\n"; });
    tm.addTask("will-run", "ui", []
               { std::cout << "  [task] will run\n"; });

    tm.cancelProject("match");
    std::cout << "pending after cancel(match): " << tm.pending() << "\n";
    tm.runAll();
    std::cout << "final completed: " << tm.completedCount()
              << " / total: " << tm.totalCount()
              << " (" << tm.completionPercent() << "%)\n";
}

int main(int argc, char **argv)
{
    if (argc > 1 && std::string(argv[1]) == "--smoke-test")
    {
        demoClasses();
        demoTasks();
        std::cout << "smoke ok\n";
        return 0;
    }

    std::cout << "Tanks2D v0.3 (tasks)\n";
    demoClasses();
    demoTasks();
    return 0;
}