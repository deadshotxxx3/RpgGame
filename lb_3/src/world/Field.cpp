#include "world/Field.hpp"
#include <stdexcept>
#include <utility>

namespace {
	constexpr int kMinFieldSize = 10;
	constexpr int kMaxFieldSize = 25;

	constexpr int kExpPerKillEnemy = 10;
	constexpr int kExpPerKillFactory = 20;

	constexpr int kFactorySize = 2;
	constexpr Point kNoFactory{-1, -1};
	constexpr Point kNoPlayer{-1, -1};
}

Field::Field(int width, int height)
	: width_(width), height_(height), playerPosition_(kNoPlayer) {
	if (width < kMinFieldSize || width > kMaxFieldSize ||
			height < kMinFieldSize || height > kMaxFieldSize) {
		throw std::invalid_argument("Field: ширина и высота должны быть от 10 до 25");
	}

	cells_.resize(height_, std::vector<Cell>(width_));
}

bool Field::isWithinBounds(Point position) const {
	return position.x >= 0 && position.x < width_ &&
		position.y >= 0 && position.y < height_;
}

bool Field::isPassable(Point position) const {
	return isWithinBounds(position) && cells_[position.y][position.x].isPassable();
}

int Field::getCellCost(Point position) const {
	if (!isWithinBounds(position)) {
		throw std::out_of_range("Field: координаты за пределами поля");
	}
	return cells_[position.y][position.x].getCost();
}

bool Field::hasCellStatuses(Point position) const {
	return isWithinBounds(position) && cells_[position.y][position.x].hasStatuses();
}

const Cell& Field::getCell(Point position) const {
	if (!isWithinBounds(position)) {
		throw std::out_of_range("Field: координаты за пределами поля");
	}
	return cells_[position.y][position.x];
}

void Field::setCell(Point position, const Cell& cell) {
	if (!isWithinBounds(position)) {
		throw std::out_of_range("Field: координаты за пределами поля");
	}
	if (!cell.isPassable() && (hasRobotAt(position) || isPartOfAnyFactory(position))) {
		throw std::invalid_argument("Field: нельзя сделать занятую клетку непроходимой");
	}
	cells_[position.y][position.x] = cell;
}

bool Field::canPlaceRobotAt(Point position) const {
	return isPassable(position) && !hasRobotAt(position) && !isPartOfAnyFactory(position);
}

bool Field::canPlaceFactoryAt(Point topLeft) const {
	for (int dy = 0; dy < kFactorySize; ++dy) {
		for (int dx = 0; dx < kFactorySize; ++dx) {
			if (!canPlaceRobotAt(topLeft + Point{dx, dy})) {
				return false;
			}
		}
	}
	return true;
}

bool Field::spawnPlayer(Point position, Robot robot) {
	if (!spawnRobot(position, std::move(robot))) {
		return false;
	}
	playerPosition_ = position;
	return true;
}

bool Field::spawnRobot(Point position, Robot robot) {
	if (!canPlaceRobotAt(position)) {
		return false;
	}
	robots_.emplace(position, std::move(robot));
	return true;
}

bool Field::spawnFactory(Point topLeft, RobotFactory factory) {
	if (!canPlaceFactoryAt(topLeft)) {
		return false;
	}
	factories_.emplace(topLeft, std::move(factory));
	return true;
}

Robot Field::takePlayer() {
	auto node = robots_.extract(playerPosition_);
	if (node.empty()) {
		throw std::logic_error("Field: на поле нет игрока");
	}
	playerPosition_ = kNoPlayer;
	return std::move(node.mapped());
}

bool Field::hasRobotAt(Point position) const {
	return robots_.find(position) != robots_.end();
}

bool Field::isPlayerDead() const {
	auto it = robots_.find(playerPosition_);
	return it == robots_.end() || it->second.isDead();
}

std::vector<Point> Field::getRobotPositions() const {
	std::vector<Point> positions;
	for (const auto& pair : robots_) {
		positions.push_back(pair.first);
	}
	return positions;
}

Robot& Field::getRobotAt(Point position) {
	auto it = robots_.find(position);
	if (it == robots_.end()) {
		throw std::runtime_error("Field: в этой клетке нет робота");
	}
	return it->second;
}

const Robot& Field::getRobotAt(Point position) const {
	auto it = robots_.find(position);
	if (it == robots_.end()) {
		throw std::runtime_error("Field: в этой клетке нет робота");
	}
	return it->second;
}

bool Field::isPartOfAnyFactory(Point position) const {
	return findFactoryContaining(position) != kNoFactory;
}

Point Field::findFactoryContaining(Point position) const {
	for (const auto& pair : factories_) {
		Point topLeft = pair.first;
		bool insideByX = position.x >= topLeft.x && position.x < topLeft.x + kFactorySize;
		bool insideByY = position.y >= topLeft.y && position.y < topLeft.y + kFactorySize;
		if (insideByX && insideByY) {
			return topLeft;
		}
	}
	return kNoFactory;
}

std::vector<Point> Field::getFactoryPositions() const {
	std::vector<Point> positions;
	for (const auto& pair : factories_) {
		positions.push_back(pair.first);
	}
	return positions;
}

const RobotFactory& Field::getFactoryAt(Point topLeft) const {
	auto it = factories_.find(topLeft);
	if (it == factories_.end()) {
		throw std::runtime_error("Field: в этой клетке нет завода");
	}
	return it->second;
}

std::vector<Point> Field::getFactoriesNear(Point center, int radius) const {
	std::vector<Point> nearFactories;
	for (const auto& pair : factories_) {
		Point topLeft = pair.first;
		bool isNear = false;
		for (int dy = 0; dy < kFactorySize; ++dy) {
			for (int dx = 0; dx < kFactorySize; ++dx) {
				if (center.distanceTo(topLeft + Point{dx, dy}) <= radius) {
					isNear = true;
				}
			}
		}

		if (isNear) {
			nearFactories.push_back(topLeft);
		}
	}
	return nearFactories;
}

MoveStepResult Field::moveRobotStep(Point from, Point step, int& remainingSpeed) {
	Robot& robot = getRobotAt(from);
	if (!robot.canMove()) {
		return MoveStepResult::SLOWED;
	}

	Point next = from + step;
	if (!isWithinBounds(next)) {
		return MoveStepResult::OUT_OF_BOUNDS;
	}

	Point factoryTopLeft = findFactoryContaining(next);
	if (factoryTopLeft != kNoFactory) {
		if (robot.getStats().team == TypeRobot::HOSTILE) {
			return MoveStepResult::BLOCKED;
		}
		damageFactory(from, next, robot.getDamage());
		return MoveStepResult::INTERACTED;
	}

	if (!isPassable(next)) {
		return MoveStepResult::BLOCKED;
	}

	if (hasRobotAt(next)) {
		robot.interact(getRobotAt(next));
		removeIfDead(next, from);
		return MoveStepResult::INTERACTED;
	}

	int cost = getCellCost(next);
	if (cost > remainingSpeed) {
		return MoveStepResult::NOT_ENOUGH_SPEED;
	}
	remainingSpeed -= cost;

	relocateRobot(from, next);
	return MoveStepResult::MOVED;
}

bool Field::teleportRobot(Point from, Point to) {
	if (!hasRobotAt(from) || !canPlaceRobotAt(to)) {
		return false;
	}
	relocateRobot(from, to);
	return true;
}

void Field::damageRobot(Point attacker, Point target, int damage) {
	getRobotAt(target).takeDamage(damage);
	removeIfDead(target, attacker);
}

void Field::endTurn() {
	for (auto& pair : robots_) {
		pair.second.endTurn();
	}
	removeDeadRobots();

	for (auto& pair : factories_) {
		if (pair.second.tick()) {
			spawnEnemyNear(pair.first, pair.second);
		}
	}
}

void Field::relocateRobot(Point from, Point to) {
	auto node = robots_.extract(from);
	node.key() = to;
	robots_.insert(std::move(node));

	if (from == playerPosition_) {
		playerPosition_ = to;
	}
	applyCellStatuses(to);
}

void Field::applyCellStatuses(Point position) {
	Cell& cell = cells_[position.y][position.x];
	if (!cell.hasStatuses()) {
		return;
	}

	Robot& robot = getRobotAt(position);
	for (StatusType type : cell.getStatuses()) {
		robot.addStatus(statusFactory_.createCellStatus(type));
	}
	cell.removeStatus(random_.nextInt(0, cell.getStatusCount() - 1));
}

void Field::damageFactory(Point attacker, Point factoryCell, int damage) {
	Point factoryTopLeft = findFactoryContaining(factoryCell);
	if (factoryTopLeft == kNoFactory) {
		throw std::runtime_error("Field: в этой клетке нет завода");
	}

	RobotFactory& factory = factories_.at(factoryTopLeft);
	factory.takeDamage(damage);
	if (factory.isDestroyed()) {
		factories_.erase(factoryTopLeft);
		getRobotAt(attacker).addExp(kExpPerKillFactory);
	}
}

void Field::removeIfDead(Point position, Point killerPosition) {
	Robot& victim = getRobotAt(position);
	if (!victim.isDead()) {
		return;
	}

	Robot& killer = getRobotAt(killerPosition);
	bool wasEnemy = killer.getStats().team != victim.getStats().team;
	robots_.erase(position);
	if (wasEnemy) {
		killer.addExp(kExpPerKillEnemy);
	}
}

void Field::removeDeadRobots() {
	for (auto it = robots_.begin(); it != robots_.end();) {
		if (it->second.isDead()) {
			it = robots_.erase(it);
		}
		else {
			++it;
		}
	}
}

void Field::spawnEnemyNear(Point factoryTopLeft, RobotFactory& factory) {
	for (int y = factoryTopLeft.y - 1; y <= factoryTopLeft.y + kFactorySize; ++y) {
		for (int x = factoryTopLeft.x - 1; x <= factoryTopLeft.x + kFactorySize; ++x) {
			Point candidate{x, y};
			if (canPlaceRobotAt(candidate)) {
				robots_.emplace(candidate, factory.createEnemy());
				return;
			}
		}
	}
}
