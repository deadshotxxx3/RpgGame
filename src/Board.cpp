#include "Board.h"
#include <utility>

Board::Board(int width, int height){
    if (width < 10 || width > 25 || height < 10 || height > 25) 
        throw std::invalid_argument("Error: The board size must be between 10x10 and 25x25.");
    width_ = width; height_ = height;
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

void Board::generateImpassableCells(){
    board_.resize(height_, std::vector<Cell>(width_, Cell()));
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(1, 100);
    for (int i = 0; i < height_; ++i){
        for (int j = 0; j < width_; ++j){

            int impassableChance = 15;

            if (dist(gen) < impassableChance) board_[i][j] = Cell(TypeCell::IMPASSABLE);
        }
    }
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
    defender.takeDamage(attacker.getDamage());
}

bool Board::attack(Player& entity, Point targetPoint){
    int range = entity.getRange();
    if (range >= getPlayerPosition().distanceTo(targetPoint)){
        
    }

}
