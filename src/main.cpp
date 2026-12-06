#include <iostream>
#include <string>
#include <memory>
#include <thread>
#include <chrono>
#include <atomic>
#include "db/Database.h"
#include "game/Tank.h"
#include "game/Bullet.h"
#include "game/Repository.h"
#include "game/TaskManager.h"
#include "game/Match.h"
#include "threads/PhysicsThread.h"
#include "threads/AntiCheat.h"
#include <cstdlib>
// ---------- Этап 2: классы ----------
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

// ---------- Этап 3: TaskManager ----------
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

// ---------- Этап 4: Match ----------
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

// ---------- Этап 5: PhysicsThread ----------
static void demoPhysics()
{
    std::cout << "\n--- Physics thread (3 sec) ---\n";

    std::atomic<int> tickCount{0};

    PhysicsThread phys([&tickCount](float /*dt*/)
                       { tickCount++; }, 60.f);

    phys.start();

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

    PhysicsThread phys([&m](float dt)
                       { m.tick(dt); }, 60.f);
    phys.start();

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

// ---------- Этап 6: AntiCheat ----------
static void demoAntiCheat()
{
    std::cout << "\n--- AntiCheat parallel scan ---\n";

    auto files = AntiCheat::listLogs("test_logs");
    std::cout << "found " << files.size() << " log files\n";

    auto t0 = std::chrono::steady_clock::now();
    auto hits1 = AntiCheat::scan(files, "hack", 1);
    auto t1 = std::chrono::steady_clock::now();

    auto t2 = std::chrono::steady_clock::now();
    auto hits4 = AntiCheat::scan(files, "hack", 4);
    auto t3 = std::chrono::steady_clock::now();

    auto ms = [](auto a, auto b)
    {
        return std::chrono::duration_cast<std::chrono::milliseconds>(b - a).count();
    };

    std::cout << "seq (1 thread): " << hits1.size() << " hits in "
              << ms(t0, t1) << " ms\n";
    std::cout << "par (4 thread): " << hits4.size() << " hits in "
              << ms(t2, t3) << " ms\n";

    for (auto &h : hits4)
        std::cout << "  hit: " << h << "\n";

    auto p1 = AntiCheat::scan({"test_logs/player1.log"}, "speed_hack", 1);
    auto p2 = AntiCheat::scan({"test_logs/player2.log"}, "aimbot", 1);
    std::cout << "player1 uses speed_hack: " << (!p1.empty() ? "YES" : "no") << "\n";
    std::cout << "player2 uses aimbot:     " << (!p2.empty() ? "YES" : "no") << "\n";
}
static void demoDatabase()
{
    std::cout << "\n--- Database (PostgreSQL) ---\n";

    const char *env = std::getenv("TANKS_DB");
    std::string connStr = env ? env
                              : "host=localhost port=5432 dbname=tanks user=postgres password=postgres";

    Database db(connStr);
    if (!db.connect())
    {
        std::cout << "DB not available, skipping demo\n";
        return;
    }

    db.ensurePlayer("Alice");
    db.ensurePlayer("Bob");
    db.ensurePlayer("Carol");

    // Записать матч через транзакцию (Лаба №8)
    db.endMatchTransaction("Alice", "Bob", 3, 1, 120);

    // Посмотреть табло
    auto top = db.leaderboard(5);
    std::cout << "Leaderboard:\n";
    for (auto &[name, wins] : top)
    {
        std::cout << "  " << name << " — " << wins << " wins\n";
    }
}
// ---------- main ----------
int main(int argc, char **argv)
{
    if (argc > 1 && std::string(argv[1]) == "--smoke-test")
    {
        demoClasses();
        demoTasks();
        demoMatch();
        demoPhysics();
        demoMatchWithThread();
        demoAntiCheat();
        std::cout << "smoke ok\n";
        return 0;
    }

    std::cout << "Tanks2D v0.6 (anti-cheat)\n";
    demoClasses();
    demoTasks();
    demoMatch();
    demoPhysics();
    demoMatchWithThread();
    demoAntiCheat();
    demoDatabase();
    return 0;
}