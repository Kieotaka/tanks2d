#include "TaskManager.h"

int TaskManager::addTask(const std::string &name,
                         const std::string &project,
                         std::function<void()> action)
{
    std::lock_guard<std::mutex> lk(mtx_);
    Task t{nextId_++, name, project, std::move(action)};
    queue_.push(t);
    projectTasks_[project].push_back(t.id);
    total_++;
    return t.id;
}

void TaskManager::runAll()
{
    // Забираем задачи под мьютексом, выполняем — без него,
    // чтобы action не мог заблокировать менеджер.
    std::queue<Task> local;
    {
        std::lock_guard<std::mutex> lk(mtx_);
        std::swap(local, queue_);
    }

    while (!local.empty())
    {
        Task t = local.front();
        local.pop();

        // Задача могла быть отменена через cancelProject
        bool stillValid = false;
        {
            std::lock_guard<std::mutex> lk(mtx_);
            auto it = projectTasks_.find(t.project);
            if (it != projectTasks_.end())
            {
                for (int id : it->second)
                {
                    if (id == t.id)
                    {
                        stillValid = true;
                        break;
                    }
                }
            }
        }
        if (!stillValid)
            continue;

        if (t.action)
            t.action();

        std::lock_guard<std::mutex> lk(mtx_);
        completed_++;
    }
}

void TaskManager::cancelProject(const std::string &project)
{
    std::lock_guard<std::mutex> lk(mtx_);

    auto it = projectTasks_.find(project);
    if (it == projectTasks_.end())
        return;

    std::vector<int> ids = it->second;

    // Пересобираем очередь без задач этого проекта
    std::queue<Task> kept;
    while (!queue_.empty())
    {
        Task t = queue_.front();
        queue_.pop();

        bool cancel = false;
        for (int id : ids)
        {
            if (id == t.id)
            {
                cancel = true;
                break;
            }
        }
        if (!cancel)
            kept.push(t);
    }
    queue_ = std::move(kept);

    projectTasks_.erase(it);
}

size_t TaskManager::pending() const
{
    std::lock_guard<std::mutex> lk(mtx_);
    return queue_.size();
}

int TaskManager::completedCount() const
{
    std::lock_guard<std::mutex> lk(mtx_);
    return completed_;
}

int TaskManager::totalCount() const
{
    std::lock_guard<std::mutex> lk(mtx_);
    return total_;
}

double TaskManager::completionPercent() const
{
    std::lock_guard<std::mutex> lk(mtx_);
    if (total_ == 0)
        return 0.0;
    return 100.0 * static_cast<double>(completed_) / static_cast<double>(total_);
}

void TaskManager::reset()
{
    std::lock_guard<std::mutex> lk(mtx_);
    queue_ = std::queue<Task>();
    projectTasks_.clear();
    nextId_ = 1;
    completed_ = 0;
    total_ = 0;
}