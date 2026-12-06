#include <iostream>
#include <string>
#include <memory>

#include "game/Tank.h"
#include "game/Bullet.h"
#include "game/Repository.h"

// Небольшая демонстрация, что классы работают (для CI)
static void demo()
{
    Tank t1(1, "Player1", 100.f, 100.f);
    Tank t2(2, "Player2", 700.f, 500.f);

    // Индексатор (Лаба №2)
    t1[SLOT_ROCKET] = 5;
    std::cout << "t1 rockets: " << t1[SLOT_ROCKET] << "\n";
    std::cout << "t1 hpMax: " << t1.hpMax() << "\n";

    // Движение
    t1.right = true;
    t1.update(0.1f);
    std::cout << "t1 x after move: " << t1.x << "\n";

    // Repository + Bullet (Лаба №3)
    Repository<Bullet> bullets;
    bullets.add(std::make_shared<Bullet>(t1.x, t1.y, 1.f, 0.f, 1));
    std::cout << "bullets: " << bullets.size() << "\n";

    for (auto &b : bullets.snapshot())
        b->update(0.1f);
    std::cout << "bullet x: " << bullets.snapshot()[0]->x << "\n";
}

int main(int argc, char **argv)
{
    if (argc > 1 && std::string(argv[1]) == "--smoke-test")
    {
        demo(); // проверяем, что классы не падают
        std::cout << "smoke ok\n";
        return 0;
    }

    std::cout << "Tanks2D v0.2 (classes only)\n";
    demo();
    return 0;
}