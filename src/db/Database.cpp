#include "Database.h"
#include <pqxx/pqxx>
#include <iostream>

Database::Database(const std::string &connStr) : connStr_(connStr) {}

Database::~Database()
{
    disconnect();
}

bool Database::connect()
{
    try
    {
        conn_ = std::make_unique<pqxx::connection>(connStr_);
        return conn_->is_open();
    }
    catch (const std::exception &e)
    {
        std::cerr << "[DB] connect error: " << e.what() << "\n";
        return false;
    }
}

void Database::disconnect()
{
    if (conn_)
    {
        try
        {
            conn_->close();
        }
        catch (...)
        {
        } // было disconnect()
        conn_.reset();
    }
}

bool Database::isConnected() const
{
    return conn_ && conn_->is_open();
}

void Database::ensurePlayer(const std::string &name)
{
    if (!conn_)
        return;
    try
    {
        pqxx::work tx(*conn_);
        tx.exec_params(
            "INSERT INTO players(name) VALUES($1) "
            "ON CONFLICT(name) DO NOTHING",
            name);
        tx.commit();
    }
    catch (const std::exception &e)
    {
        std::cerr << "[DB] ensurePlayer error: " << e.what() << "\n";
    }
}

void Database::endMatchTransaction(const std::string &p1, const std::string &p2,
                                   int score1, int score2, int durationSec)
{
    if (!conn_)
        return;

    try
    {
        pqxx::work tx(*conn_);

        // 1. Записать матч
        tx.exec_params(
            "INSERT INTO matches(player1,player2,score1,score2,duration_sec) "
            "VALUES($1,$2,$3,$4,$5)",
            p1, p2, score1, score2, durationSec);

        // 2. Обновить статистику победителя и проигравшего
        const std::string &winner = (score1 >= score2) ? p1 : p2;
        const std::string &loser = (score1 >= score2) ? p2 : p1;

        tx.exec_params("UPDATE players SET wins = wins + 1 WHERE name = $1", winner);
        tx.exec_params("UPDATE players SET losses = losses + 1 WHERE name = $1", loser);

        // 3. Если кто-то набрал 3+ очка — выдать достижение
        int maxScore = std::max(score1, score2);
        if (maxScore >= 3)
        {
            tx.exec_params(
                "INSERT INTO achievements(player,title) VALUES($1,$2)",
                winner, "Hat-trick (3+ kills)");
        }

        tx.commit();
    }
    catch (const std::exception &e)
    {
        std::cerr << "[DB] endMatchTransaction ROLLBACK: " << e.what() << "\n";
    }
}

std::vector<std::pair<std::string, int>> Database::leaderboard(int limit)
{
    std::vector<std::pair<std::string, int>> res;
    if (!conn_)
        return res;
    try
    {
        pqxx::work tx(*conn_);
        auto rows = tx.exec_params(
            "SELECT name, wins FROM players ORDER BY wins DESC, name ASC LIMIT $1",
            limit);
        for (const auto &row : rows)
        {
            res.emplace_back(row["name"].as<std::string>(),
                             row["wins"].as<int>());
        }
    }
    catch (const std::exception &e)
    {
        std::cerr << "[DB] leaderboard error: " << e.what() << "\n";
    }
    return res;
}