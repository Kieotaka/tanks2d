#include "AntiCheat.h"

#include <fstream>
#include <sstream>
#include <thread>
#include <mutex>
#include <atomic>
#include <filesystem>

namespace fs = std::filesystem;

std::vector<std::string> AntiCheat::scan(const std::vector<std::string> &files,
                                         const std::string &pattern,
                                         int threadCount)
{
    std::vector<std::string> results;
    std::mutex resMtx;
    std::atomic<size_t> idx{0};

    if (threadCount < 1)
        threadCount = 1;
    if (threadCount > static_cast<int>(files.size()))
        threadCount = static_cast<int>(files.size());
    if (threadCount == 0)
        return results;

    auto worker = [&]()
    {
        while (true)
        {
            size_t i = idx.fetch_add(1);
            if (i >= files.size())
                break;

            std::ifstream f(files[i], std::ios::binary);
            if (!f.is_open())
                continue;

            std::stringstream ss;
            ss << f.rdbuf();
            std::string content = ss.str();

            if (content.find(pattern) != std::string::npos)
            {
                std::lock_guard<std::mutex> lk(resMtx);
                results.push_back(files[i]);
            }
        }
    };

    std::vector<std::thread> pool;
    pool.reserve(threadCount);
    for (int i = 0; i < threadCount; ++i)
    {
        pool.emplace_back(worker);
    }
    for (auto &t : pool)
        t.join();

    return results;
}

std::vector<std::string> AntiCheat::listLogs(const std::string &dir)
{
    std::vector<std::string> out;
    std::error_code ec;
    for (auto &entry : fs::directory_iterator(dir, ec))
    {
        if (ec)
            break;
        if (!entry.is_regular_file())
            continue;
        if (entry.path().extension() == ".log")
        {
            out.push_back(entry.path().string());
        }
    }
    return out;
}