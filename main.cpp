#include "world/Board.h"
#include "entities/Player.h"
#include "entities/Enemy.h"
#include "entities/EnemyBuilding.h"
#include <iostream>
#include <random>

void printState(const Board& board, const Player& player) {
    Point playerPos = board.getPlayerPosition();
    std::cout << "\n--- State ---\n";
    std::cout << "Player at (" << playerPos.x << ", " << playerPos.y << ") "
              << "HP: " << player.getHp()
              << " | Slowed: " << (player.isSlowed() ? "yes" : "no") << "\n";

    for (const auto& enemyPos : board.getEnemiesPosition()) {
        std::cout << "  Enemy at (" << enemyPos.x << ", " << enemyPos.y << ") "
                  << "HP: " << board.getEnemyHp(enemyPos) << "\n";
    }
    for (const auto& buildingPos : board.getBuildingPosition()) {
        std::cout << "  Building at (" << buildingPos.x << ", " << buildingPos.y << ")\n";
    }
    std::cout << "-------------\n";
}

void spawnInitialEnemiesAndBuildings(Board& board) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distX(0, board.getWidth() - 1);
    std::uniform_int_distribution<int> distY(0, board.getHeight() - 1);

    int enemiesSpawned = 0;
    int attempts = 0;
    while (enemiesSpawned < 4 && attempts < 200) {
        Point candidate{distX(gen), distY(gen)};
        if (board.spawnEnemy(candidate, Enemy(10, 3, 5, 5))) {
            ++enemiesSpawned;
        }
        ++attempts;
    }

    attempts = 0;
    while (attempts < 200) {
        Point candidate{distX(gen), distY(gen)};
        if (board.spawnBuilding(candidate, EnemyBuilding(1, 5, 15, 8, 2, 0, 0))) {
            break;
        }
        ++attempts;
    }
}

void printHelp() {
    std::cout << "\nCommands:\n"
              << "  w/a/s/d - move up/left/down/right\n"
              << "  f x y   - attack target at coordinates x y\n"
              << "  c       - switch combat mode (melee/ranged)\n"
              << "  h       - show this help\n"
              << "  q       - quit\n";
}

int main() {
    Board board(12, 12);
    // hp=20, damage=5, agility=5, lucky=5
    Player player(20, 5, 5, 5);

    spawnInitialEnemiesAndBuildings(board);

    std::cout << "=== RPG Game (console test mode) ===\n";
    printHelp();
    printState(board, player);

    while (!player.isDead()) {
        std::cout << "\n> ";
        char command;
        std::cin >> command;
        if (!std::cin) break;

        bool actionTaken = false;

        if (command == 'q') {
            break;
        } else if (command == 'h') {
            printHelp();
            continue;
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
            std::cout << (hit ? "Attack landed.\n" : "Attack missed, out of range, or no target.\n");
            actionTaken = true;
        } else if (command == 'c') {
            player.switchCombatMode();
            std::cout << "Combat mode switched.\n";
            actionTaken = true;
        } else {
            std::cout << "Unknown command. Type 'h' for help.\n";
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

        printState(board, player);

        if (player.isDead()) {
            std::cout << "\n=== GAME OVER: player died ===\n";
        }
    }

    std::cout << "\nGoodbye.\n";
    return 0;
}