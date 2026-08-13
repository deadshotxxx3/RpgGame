#pragma once

#include "Enemy.h"
#include "Cell.h"
#include "Point.h"
#include "Direction.h"
#include "Player.h"
#include <random>
#include <vector>
#include <map>
#include <stdexcept>

class Board{
public:
    Board(int width, int height);
    Board(const Board& other);
    Board(Board&& other) noexcept;
    Board& operator=(const Board& other);
    Board& operator=(Board&& other) noexcept;
    ~Board() = default;

    Point getPlayerPosition() const {
        return playerPosition_;
    }

    std::vector<Point> getEnemiesPosition() const;

    bool movePlayer(Direction direction, Player& player);
    bool moveEnemy(Point enemyPosition, Direction direction, Player& player);

    bool attack(Player& Player, Point targetPoint);

private:
    std::vector<std::vector<Cell>> board_;
    Point playerPosition_;
    std::map<Point, Enemy> enemiesPosition_;
    int width_;
    int height_;
    void spawnPlayer();
    bool allPassableCellsReachable() const;
    void generateImpassableCells();
    void resolveCombat(Entity& attacker ,Entity& defender);
};

