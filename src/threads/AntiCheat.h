#pragma once
#include <string>
#include <vector>

// Параллельный grep для античита (Лаба №10)
class AntiCheat
{
public:
    // Сканирует files в поисках pattern, используя threadCount потоков.
    // Возвращает список файлов, где найдено совпадение.
    static std::vector<std::string> scan(const std::vector<std::string> &files,
                                         const std::string &pattern,
                                         int threadCount = 4);

    // Утилита: прочитать все .log файлы из директории (не рекурсивно)
    static std::vector<std::string> listLogs(const std::string &dir);
};