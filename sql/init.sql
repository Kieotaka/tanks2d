-- Инициализация базы данных Tanks2D
-- Запуск: sudo -u postgres psql -d tanks -f sql/init.sql

CREATE TABLE IF NOT EXISTS players (
    id SERIAL PRIMARY KEY,
    name VARCHAR(64) UNIQUE NOT NULL,
    wins INT DEFAULT 0,
    losses INT DEFAULT 0
);

CREATE TABLE IF NOT EXISTS matches (
    id SERIAL PRIMARY KEY,
    player1 VARCHAR(64) NOT NULL,
    player2 VARCHAR(64) NOT NULL,
    score1 INT NOT NULL,
    score2 INT NOT NULL,
    duration_sec INT NOT NULL,
    played_at TIMESTAMP DEFAULT NOW()
);

CREATE TABLE IF NOT EXISTS achievements (
    id SERIAL PRIMARY KEY,
    player VARCHAR(64) NOT NULL,
    title VARCHAR(128) NOT NULL,
    awarded_at TIMESTAMP DEFAULT NOW()
);