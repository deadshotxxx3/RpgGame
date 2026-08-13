#include "Board.h"
#include <utility>
#include <queue>

Board::Board(int width, int height){
    if (width < 10 || width > 25 || height < 10 || height > 25) 
        throw std::invalid_argument("Error: The board size must be between 10x10 and 25x25.");
    width_ = width; height_ = height;
    board_.resize(height_, std::vector<Cell>(width_, Cell()));
    spawnPlayer();
    generateImpassableCells();
}

Board::Board(const Board& other) 
    : board_(other.board_),
      playerPosition_(other.playerPosition_),
      enemiesPosition_(other.enemiesPosition_),
      width_(other.width_),
      height_(other.height_) {}

Board::Board(Board&& other) noexcept
    : board_(std::move(other.board_)),
      playerPosition_(std::move(other.playerPosition_)),
      enemiesPosition_(std::move(other.enemiesPosition_)),
      width_(std::exchange(other.width_, 0)),
      height_(std::exchange(other.height_, 0)) {}

Board& Board::operator=(const Board& other) {
    if (this != &other) {
        board_ = other.board_;
        playerPosition_ = other.playerPosition_;
        enemiesPosition_ = other.enemiesPosition_;
        width_ = other.width_;
        height_ = other.height_;
    }
    return *this;
}

Board& Board::operator=(Board&& other) noexcept {
    if (this != &other) {
        board_ = std::move(other.board_);
        playerPosition_ = std::move(other.playerPosition_);
        enemiesPosition_ = std::move(other.enemiesPosition_);
        width_ = std::exchange(other.width_, 0);
        height_ = std::exchange(other.height_, 0);
    }
    return *this;
}

void Board::spawnPlayer() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distX(0, width_ - 1);
    std::uniform_int_distribution<int> distY(0, height_ - 1);
    playerPosition_ = Point{distX(gen), distY(gen)};
}

void Board::generateImpassableCells() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(1, 100);
    const int impassableChance = 15;
    const int maxAttempts = 10;

    for (int attempt = 0; attempt < maxAttempts; ++attempt) {
        board_.assign(height_, std::vector<Cell>(width_, Cell()));

        for (int y = 0; y < height_; ++y) {
            for (int x = 0; x < width_; ++x) {
                Point current{x, y};
                if (playerPosition_.distanceTo(current) <= 1) {
                    continue;
                }
                if (dist(gen) < impassableChance) {
                    board_[y][x] = Cell(TypeCell::IMPASSABLE);
                }
            }
        }

        if (allPassableCellsReachable()) {
            return;
        }
    }
}

bool Board::allPassableCellsReachable() const {
    int passableCount = 0;
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            if (!board_[y][x].isImpassable()) ++passableCount;
        }
    }

    std::vector<std::vector<bool>> visited(height_, std::vector<bool>(width_, false));
    std::queue<Point> toVisit;
    toVisit.push(playerPosition_);
    visited[playerPosition_.y][playerPosition_.x] = true;
    int visitedCount = 1;

    const Direction allDirections[] = {
        Direction::UP, Direction::DOWN, Direction::LEFT, Direction::RIGHT
    };

    while (!toVisit.empty()) {
        Point current = toVisit.front();
        toVisit.pop();
        for (Direction direction : allDirections) {
            Point next = current.movedBy(direction);
            if (next.x < 0 || next.x >= width_ || next.y < 0 || next.y >= height_) continue;
            if (visited[next.y][next.x]) continue;
            if (board_[next.y][next.x].isImpassable()) continue;
            visited[next.y][next.x] = true;
            ++visitedCount;
            toVisit.push(next);
        }
    }
    return visitedCount == passableCount;
}

std::vector<Point> Board::getEnemiesPosition() const {
    std::vector<Point> position;
    for (const auto& pair : enemiesPosition_) {
        position.push_back(pair.first);
    }
    return position;
}

bool Board::movePlayer(Direction direction, Player& player){
    Point newPoint = playerPosition_.movedBy(direction);
    if (newPoint.x < 0 || newPoint.x >= width_ || newPoint.y < 0 || newPoint.y >= height_) 
        return false;
    if (board_[newPoint.y][newPoint.x].isImpassable())
        return false;

    playerPosition_ = newPoint;
    return true;
}

void Board::resolveCombat(Entity& attacker, Entity& defender) {
    defender.takeDamage(attacker.getDamage()); // Поменять когда появится значение ловкости
}

bool Board::attack(Player& player, Point targetPoint) {
    if (getPlayerPosition().distanceTo(targetPoint) > player.getRange()) {
        return false;
    }

    auto enemyIt = enemiesPosition_.find(targetPoint);
    if (enemyIt == enemiesPosition_.end()) {
        return false;
    }

    resolveCombat(player, enemyIt->second);

    if (enemyIt->second.isDead()) {
        enemiesPosition_.erase(enemyIt);
    }
    return true;
}