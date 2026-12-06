#pragma once
#include "GameObject.h"

class Bullet : public GameObject
{
public:
    Bullet(float x, float y, float dx, float dy, int owner, float speed = 400.f);

    void update(float dt) override;
    std::string type() const override { return "bullet"; }

    float vx, vy;
    int owner;            // 1 или 2
    float lifetime = 3.f; // секунд до самоуничтожения
};