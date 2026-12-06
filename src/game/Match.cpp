#include "Match.h"
#include <cmath>

Match::Match(const std::string &p1, const std::string &p2)
    : player1Name(p1), player2Name(p2)
{
    t1_ = std::make_shared<Tank>(1, p1, 100.f, 100.f);
    t2_ = std::make_shared<Tank>(2, p2, 700.f, 500.f);
}

Match::~Match()
{
    stop();
}

void Match::start()
{
    if (running_.exchange(true))
        return; // уже запущен
    startTime_ = std::chrono::steady_clock::now();

    // Задачи матча (Лаба №4): спавн танков через TaskManager
    tasks_.addTask("spawn-tank-1", "match", [this]
                   {
        t1_->hp = t1_->hpMax();
        t1_->alive = true;
        t1_->x = 100.f;
        t1_->y = 100.f; });
    tasks_.addTask("spawn-tank-2", "match", [this]
                   {
        t2_->hp = t2_->hpMax();
        t2_->alive = true;
        t2_->x = 700.f;
        t2_->y = 500.f; });
    tasks_.runAll();
}

void Match::stop()
{
    running_ = false;
}

std::shared_ptr<Tank> Match::tank(int player)
{
    std::lock_guard<std::mutex> lk(mtx_);
    return player == 1 ? t1_ : t2_;
}

int Match::score(int player) const
{
    return player == 1 ? score1_.load() : score2_.load();
}

int Match::durationSec() const
{
    auto now = std::chrono::steady_clock::now();
    return static_cast<int>(
        std::chrono::duration_cast<std::chrono::seconds>(now - startTime_).count());
}

void Match::spawnBullet(float x, float y, float dx, float dy, int owner)
{
    auto b = std::make_shared<Bullet>(x, y, dx, dy, owner);
    bullets_.add(b);
}

void Match::tick(float dt)
{
    if (!running_)
        return;

    // 1. Движение танков
    {
        std::lock_guard<std::mutex> lk(mtx_);
        t1_->update(dt);
        t2_->update(dt);
    }

    // 2. Движение пуль
    for (auto &b : bullets_.snapshot())
        b->update(dt);

    // 3. Стрельба
    handleShooting();

    // 4. Попадания
    handleCollisions();

    // 5. Удалить мёртвые пули
    bullets_.removeDead();
}

void Match::handleShooting()
{
    auto tryShoot = [this](std::shared_ptr<Tank> t)
    {
        if (!t->shoot || t->isDead() || !t->alive)
            return;
        if (!t->canShoot())
            return; // кулдаун

        float dx = 0.f, dy = 0.f;
        if (t->angle == 0.f)
            dx = 1.f;
        if (t->angle == 180.f)
            dx = -1.f;
        if (t->angle == 270.f)
            dy = -1.f;
        if (t->angle == 90.f)
            dy = 1.f;

        if (dx != 0.f || dy != 0.f)
        {
            spawnBullet(t->x, t->y, dx, dy, t->id);
            t->resetCooldown();
        }
    };
    tryShoot(t1_);
    tryShoot(t2_);
}

void Match::handleCollisions()
{
    auto bullets = bullets_.snapshot();

    for (auto &b : bullets)
    {
        if (!b->alive)
            continue;

        auto target = (b->owner == 1) ? t2_ : t1_;
        if (!target->alive || target->isDead())
            continue;

        float dx = b->x - target->x;
        float dy = b->y - target->y;
        float rr = target->radius + b->radius;

        if (dx * dx + dy * dy < rr * rr)
        {
            b->alive = false;
            target->hp -= 10;

            if (target->hp <= 0)
            {
                target->alive = false;

                if (b->owner == 1)
                    score1_++;
                else
                    score2_++;

                // Респавн через TaskManager (Лаба №4)
                int pid = target->id;
                tasks_.addTask("respawn", "match", [this, pid]
                               { respawn(pid); });
                tasks_.runAll();
            }
        }
    }
}

void Match::respawn(int playerId)
{
    std::lock_guard<std::mutex> lk(mtx_);
    auto t = (playerId == 1) ? t1_ : t2_;
    t->hp = t->hpMax();
    t->alive = true;
    t->x = (playerId == 1) ? 100.f : 700.f;
    t->y = (playerId == 1) ? 100.f : 500.f;
}