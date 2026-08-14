#include "world/Board.h"
#include "entities/Player.h"
#include "entities/Enemy.h"
#include "entities/EnemyBuilding.h"
#include <iostream>
#include <limits>

void printBoardInfo(const Board& board, const Player& player) {
    Point playerPos = board.getPlayerPosition();
    std::cout << "Player at (" << playerPos.x << ", " << playerPos.y << ") "
              << "HP: " << player.getHp()
              << " Slowed: " << (player.isSlowed() ? "yes" : "no") << "\n";

    for (const auto& enemyPos : board.getEnemiesPosition()) {
        std::cout << "  Enemy at (" << enemyPos.x << ", " << enemyPos.y << ") "
                << "HP: " << board.getEnemyHp(enemyPos) << "\n";
    }
    for (const auto& buildingPos : board.getBuildingPosition()) {
        std::cout << "  Building at (" << buildingPos.x << ", " << buildingPos.y << ")\n";
    }
}

int main() {
    Board board(10, 10);
    Player player(20, 5);

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distX(0, board.getWidth() - 1);
    std::uniform_int_distribution<int> distY(0, board.getHeight() - 1);

    int enemiesSpawned = 0;
    while (enemiesSpawned < 3) {
        Point candidate{distX(gen), distY(gen)};
        if (board.spawnEnemy(candidate, Enemy(10, 3))) {
            ++enemiesSpawned;
        }
    }

    while (!board.spawnBuilding(Point{distX(gen), distY(gen)}, EnemyBuilding(1, 3))) {
        // повторяем, пока не найдём свободную клетку
    }

    std::cout << "=== Initial state ===\n";
    printBoardInfo(board, player);

    while (!player.isDead()) {
        std::cout << "\nCommand (w/a/s/d move, f attack x y, c switch combat mode, q quit): ";
        char command;
        std::cin >> command;
        if (!std::cin) break;

        bool actionTaken = false;

        if (command == 'q') {
            break;
        } else if (command == 'w' || command == 'a' || command == 's' || command == 'd') {
            Direction direction;
            if (command == 'w') direction = Direction::UP;
            else if (command == 's') direction = Direction::DOWN;
            else if (command == 'a') direction = Direction::LEFT;
            else direction = Direction::RIGHT;

            bool moved = board.movePlayer(direction, player);
            std::cout << (moved ? "Moved.\n" : "Move blocked.\n");
            actionTaken = true;
        } else if (command == 'f') {
            int x, y;
            std::cin >> x >> y;
            bool hit = board.attack(player, Point{x, y});
            std::cout << (hit ? "Attack hit.\n" : "Attack missed or out of range.\n");
            actionTaken = true;
        } else if (command == 'c') {
            player.switchCombatMode();
            std::cout << "Combat mode switched.\n";
            actionTaken = true;
        } else {
            std::cout << "Unknown command.\n";
        }

        if (!actionTaken) {
            continue;
        }

        for (const auto& enemyPos : board.getEnemiesPosition()) {
            board.moveEnemyAI(enemyPos, player);
        }

        for (const auto& buildingPos : board.getBuildingPosition()) {
            board.tickBuildingAt(buildingPos);
        }

        player.advanceTurn();

        std::cout << "\n=== State after turn ===\n";
        printBoardInfo(board, player);

        if (player.isDead()) {
            std::cout << "\nGame over. Player died.\n";
        }
    }

    std::cout << "Goodbye.\n";
    return 0;
}