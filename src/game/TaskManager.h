#pragma once
#include <functional>
#include <queue>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

// Одна задача (Лаба №4)
struct Task
{
    int id;
    std::string name;
    std::string project;          // проект, к которому относится задача
    std::function<void()> action; // что нужно сделать
};

class TaskManager
{
public:
    // Добавить задачу в проект. Возвращает id задачи.
    int addTask(const std::string &name,
                const std::string &project,
                std::function<void()> action);

    // Выполнить все накопленные задачи
    void runAll();

    // Каскадное удаление: удалить все задачи проекта (Лаба №4)
    void cancelProject(const std::string &project);

    // Сколько задач ещё не выполнено
    size_t pending() const;

    // Вычисляемые показатели (Лаба №4)
    int completedCount() const;
    int totalCount() const;
    double completionPercent() const;

    // Очистить всё (для тестов / нового матча)
    void reset();

private:
    mutable std::mutex mtx_;
    std::queue<Task> queue_;
    std::unordered_map<std::string, std::vector<int>> projectTasks_;
    int nextId_ = 1;
    int completed_ = 0;
    int total_ = 0;
};