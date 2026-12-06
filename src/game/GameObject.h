#pragma once
#include <string>

// Абстрактный базовый класс для всех игровых объектов (Лаба №3)
class GameObject
{
public:
    virtual ~GameObject() = default;

    // Каждый наследник обязан реализовать эти методы
    virtual void update(float dt) = 0;
    virtual std::string type() const = 0;

    // Общие поля для всех объектов
    float x = 0.f;
    float y = 0.f;
    float radius = 12.f;
    bool alive = true;
};