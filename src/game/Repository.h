#pragma once
#include <vector>
#include <mutex>
#include <memory>
#include <algorithm>

// Обобщённое потокобезопасное хранилище (Лаба №3 — шаблоны)
template <typename T>
class Repository
{
public:
    void add(std::shared_ptr<T> obj)
    {
        std::lock_guard<std::mutex> lk(mtx_);
        items_.push_back(std::move(obj));
    }

    // Возвращает копию списка — безопасно читать снаружи
    std::vector<std::shared_ptr<T>> snapshot() const
    {
        std::lock_guard<std::mutex> lk(mtx_);
        return items_;
    }

    // Удаляет объекты с alive == false
    void removeDead()
    {
        std::lock_guard<std::mutex> lk(mtx_);
        items_.erase(
            std::remove_if(items_.begin(), items_.end(),
                           [](const std::shared_ptr<T> &p)
                           { return !p->alive; }),
            items_.end());
    }

    size_t size() const
    {
        std::lock_guard<std::mutex> lk(mtx_);
        return items_.size();
    }

    void clear()
    {
        std::lock_guard<std::mutex> lk(mtx_);
        items_.clear();
    }

private:
    mutable std::mutex mtx_;
    std::vector<std::shared_ptr<T>> items_;
};