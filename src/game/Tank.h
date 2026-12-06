#pragma once
#include "GameObject.h"
#include <array>
#include <string>

// Слоты оружия (Лаба №2 — индексатор)
enum WeaponSlot
{
    SLOT_MAIN = 0,
    SLOT_ROCKET = 1,
    SLOT_COUNT = 2
};

class Tank : public GameObject
{
public:
    Tank(int id, const std::string &name, float x, float y);

    void update(float dt) override;
    std::string type() const override { return "tank"; }

    // Индексатор для доступа к слотам оружия (Лаба №2)
    int &operator[](int slot);
    const int &operator[](int slot) const;

    int id;
    std::string name;
    int hp = 100;
    float angle = 0.f; // 0=вправо, 90=вниз, 180=влево, 270=вверх
    float speed = 150.f;
    int kills = 0;

    // Управление (заполняется из GUI / консоли)
    bool up = false, down = false, left = false, right = false;
    bool shoot = false;

    // Простые свойства (Лаба №2)
    int hpMax() const { return 100; }
    bool isDead() const { return hp <= 0; }
    bool canShoot() const { return cooldown_ <= 0.f; }
    void resetCooldown() { cooldown_ = SHOOT_COOLDOWN; }

private:
    std::array<int, SLOT_COUNT> ammo_ = {999, 3};
    float cooldown_ = 0.f;
    static constexpr float SHOOT_COOLDOWN = 0.25f; // 4 выстрела в секунду
};