#include "Tank.h"

Tank::Tank(int id_, const std::string &name_, float x_, float y_)
    : id(id_), name(name_)
{
    x = x_;
    y = y_;
}

int &Tank::operator[](int slot)
{
    return ammo_[slot];
}

const int &Tank::operator[](int slot) const
{
    return ammo_[slot];
}

void Tank::update(float dt)
{
    if (!alive)
        return;
    if (cooldown_ > 0.f)
        cooldown_ -= dt;
    if (left)
    {
        x -= speed * dt;
        angle = 180.f;
    }
    if (right)
    {
        x += speed * dt;
        angle = 0.f;
    }
    if (up)
    {
        y -= speed * dt;
        angle = 270.f;
    }
    if (down)
    {
        y += speed * dt;
        angle = 90.f;
    }

    if (isDead())
        alive = false;
}