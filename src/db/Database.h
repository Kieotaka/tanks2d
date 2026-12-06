#pragma once
#include <string>
#include <vector>
#include <memory>
#include <utility>

// Вперёд-объявление, чтобы не тянуть pqxx в заголовок
namespace pqxx
{
    class connection;
}

class Database
{
public:
    explicit Database(const std::string &connStr);
    ~Database();

    Database(const Database &) = delete;
    Database &operator=(const Database &) = delete;

    bool connect();
    void disconnect();
    bool isConnected() const;

    // Игроки
    void ensurePlayer(const std::string &name);

    // Транзакция конца матча (Лаба №8): всё или ничего
    void endMatchTransaction(const std::string &p1, const std::string &p2,
                             int score1, int score2, int durationSec);

    // Табло рекордов (Лаба №5)
    std::vector<std::pair<std::string, int>> leaderboard(int limit = 10);

private:
    std::string connStr_;
    std::unique_ptr<pqxx::connection> conn_;
};