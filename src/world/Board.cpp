#include "world/Board.h"
#include <utility>
#include <queue>


Board::Board(int width, int height){
    if (width < kMinBoardSize || width > kMaxBoardSize || 
        height < kMinBoardSize || height > kMaxBoardSize) 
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
      buildingPosition_(other.buildingPosition_),
      width_(other.width_),
      height_(other.height_) {}


Board::Board(Board&& other) noexcept
    : board_(std::move(other.board_)),
      playerPosition_(std::move(other.playerPosition_)),
      enemiesPosition_(std::move(other.enemiesPosition_)),
      buildingPosition_(std::move(other.buildingPosition_)),
      width_(std::exchange(other.width_, 0)),
      height_(std::exchange(other.height_, 0)) {}


Board& Board::operator=(const Board& other) {
    if (this != &other) {
        board_ = other.board_;
        playerPosition_ = other.playerPosition_;
        enemiesPosition_ = other.enemiesPosition_;
        width_ = other.width_;
        height_ = other.height_;
        buildingPosition_ = other.buildingPosition_;
    }
    return *this;
}


Board& Board::operator=(Board&& other) noexcept {
    if (this != &other) {
        board_ = std::move(other.board_);
        playerPosition_ = std::move(other.playerPosition_);
        enemiesPosition_ = std::move(other.enemiesPosition_);
        buildingPosition_ = std::move(other.buildingPosition_);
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


bool Board::isWithinBounds(Point position) const {
    return position.x >= 0 && position.x < width_ &&
           position.y >= 0 && position.y < height_;
}


void Board::generateImpassableCells() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(1, 100);

    for (int attempt = 0; attempt < kMaxGenerationAttempts; ++attempt) {
        board_.assign(height_, std::vector<Cell>(width_, Cell()));

        for (int y = 0; y < height_; ++y) {
            for (int x = 0; x < width_; ++x) {
                Point current{x, y};
                if (playerPosition_.distanceTo(current) <= kPlayerSafeRadius) {
                    continue;
                }
                if (dist(gen) < kImpassableChancePercent) {
                    board_[y][x] = Cell(TypeCell::IMPASSABLE);
                }
            }
        }

        if (allPassableCellsReachable()) {
            return;
        }
    }
}


bool Board::isBlockedForMovement(Point position) const {
    if (!isWithinBounds(position)) return true;
    if (board_[position.y][position.x].isImpassable()) return true;
    if (buildingPosition_.find(position) != buildingPosition_.end()) return true;
    return false;
}


bool Board::spawnEnemy(Point position, Enemy enemy) {
    if (!canSpawnAt(position)) return false;
    enemiesPosition_.emplace(position, std::move(enemy));
    return true;
}


bool Board::canSpawnAt(Point position) const {
    if (!isWithinBounds(position)) return false;
    if (board_[position.y][position.x].isImpassable()) return false;
    if (playerPosition_.distanceTo(position) < kMinEnemySpawnDistance) return false;
    if (enemiesPosition_.find(position) != enemiesPosition_.end()) return false;
    if (buildingPosition_.find(position) != buildingPosition_.end()) return false;
    return true;
}


bool Board::spawnBuilding(Point position, EnemyBuilding building) {
    if (!canSpawnAt(position)) return false;
    buildingPosition_.emplace(position, std::move(building));
    return true;
}


bool Board::tickBuildingAt(Point buildingPosition) {
    auto it = buildingPosition_.find(buildingPosition);
    if (it == buildingPosition_.end()) return false;

    if (!it->second.tick()) return false;

    int spawnCount = it->second.getEnemiesToSpawnCount();
    const Direction allDirections[] = {
        Direction::UP, Direction::DOWN, Direction::LEFT, Direction::RIGHT
    };

    int spawned = 0;
    for (Direction direction : allDirections) {
        if (spawned >= spawnCount) break;
        Point candidate = buildingPosition.movedBy(direction);
        if (spawnEnemy(candidate, it->second.createEnemy())) {
            ++spawned;
        }
    }
    return true;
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


std::vector<Point> Board::getBuildingPosition() const {
    std::vector<Point> position;
    for (const auto& pair : buildingPosition_) {
        position.push_back(pair.first);
    }
    return position;
}


int Board::getEnemyHp(Point position) const {
    auto it = enemiesPosition_.find(position);
    if (it == enemiesPosition_.end()) {
        throw std::invalid_argument("No enemy at the given position.");
    }
    return it->second.getHp();
}


bool Board::movePlayer(Direction direction, Player& player){
    if (player.isSlowed()) return false;
    Point newPoint = playerPosition_.movedBy(direction);
    if (isBlockedForMovement(newPoint)) return false;
    if (enemiesPosition_.find(newPoint) != enemiesPosition_.end()) return false;

    playerPosition_ = newPoint;
    if (board_[newPoint.y][newPoint.x].isSlowing()) player.applySlow();
    return true;
}


bool Board::moveEnemy(Point enemyPosition, Direction direction, Player& player){
    auto it = enemiesPosition_.find(enemyPosition);
    if (it == enemiesPosition_.end()) return false;

    Point newPoint = enemyPosition.movedBy(direction);
    if (isBlockedForMovement(newPoint)) return false;
    if (newPoint == getPlayerPosition()){
        resolveCombat(it->second, player);
        return false;
    }
    if (enemiesPosition_.find(newPoint) != enemiesPosition_.end()) return false;

    auto nh = enemiesPosition_.extract(it);
    nh.key() = newPoint;
    enemiesPosition_.insert(std::move(nh));
    return true;
}


bool Board::moveEnemyAI(Point enemyPosition, Player& player) {
    auto it = enemiesPosition_.find(enemyPosition);
    if (it == enemiesPosition_.end()) return false;

    Direction direction = it->second.decideMove(enemyPosition, playerPosition_);
    return moveEnemy(enemyPosition, direction, player);
}


void Board::resolveCombat(Entity& attacker, Entity& defender) {
    if (!defender.dodges()) defender.takeDamage(attacker.getDamage());
}

bool Board::attack(Player& player, Point targetPoint) {
    if (getPlayerPosition().distanceTo(targetPoint) > player.getRange()) {
        return false;
    }

    auto enemyIt = enemiesPosition_.find(targetPoint);
    if (enemyIt != enemiesPosition_.end()) {
        resolveCombat(player, enemyIt->second);
        if (enemyIt->second.isDead()) {
            enemiesPosition_.erase(enemyIt);
        }
        return true;
    }

    auto buildIt = buildingPosition_.find(targetPoint);
    if (buildIt != buildingPosition_.end()) {
        buildIt->second.takeDamage(player.getDamage());
        if (buildIt->second.isDead()) {
            buildingPosition_.erase(buildIt);
        }
        return true;
    }

    return false;
}