#include "Bullet.h"

Bullet::Bullet(float x, float y, float dx, float dy, int owner, float speed)
    : vx(dx * speed), vy(dy * speed), owner(owner)
{
    this->x = x;
    this->y = y;
    this->radius = 4.f;
}

void Bullet::update(float dt)
{
    x += vx * dt;
    y += vy * dt;
    lifetime -= dt;
    if (lifetime <= 0.f)
        alive = false;
}