#pragma once

#include "Enemy.h"
#include "EnemyBuilding.h"
#include "Cell.h"
#include "Point.h"
#include "Direction.h"
#include "Player.h"
#include <random>
#include <vector>
#include <map>
#include <stdexcept>

static constexpr int kMinEnemySpawnDistance = 3;

class Board{
public:
    Board(int width, int height);
    Board(const Board& other);
    Board(Board&& other) noexcept;
    int getWidth() const { return width_; }
    int getHeight() const { return height_; }
    Board& operator=(const Board& other);
    Board& operator=(Board&& other) noexcept;
    ~Board() = default;

    Point getPlayerPosition() const {
        return playerPosition_;
    }

    std::vector<Point> getEnemiesPosition() const;
    std::vector<Point> getBuildingPosition() const;
    int getEnemyHp(Point position) const;

    bool movePlayer(Direction direction, Player& player);
    bool moveEnemy(Point enemyPosition, Direction direction, Player& player);
    bool moveEnemyAI(Point enemyPosition, Player& player);

    bool attack(Player& player, Point targetPoint);

    bool spawnEnemy(Point position, Enemy enemy);
    bool spawnBuilding(Point position, EnemyBuilding building);
    bool tickBuildingAt(Point buildingPosition);

private:
    std::vector<std::vector<Cell>> board_;
    Point playerPosition_;
    std::map<Point, Enemy> enemiesPosition_;
    std::map<Point, EnemyBuilding> buildingPosition_;
    int width_;
    int height_;
    void spawnPlayer();
    bool isWithinBounds(Point position) const;
    bool isBlockedForMovement(Point position) const;
    bool canSpawnAt(Point position) const;
    bool allPassableCellsReachable() const;
    void generateImpassableCells();
    void resolveCombat(Entity& attacker ,Entity& defender);
};

