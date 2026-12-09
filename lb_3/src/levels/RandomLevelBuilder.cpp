#include "levels/RandomLevelBuilder.hpp"
#include "levels/LevelError.hpp"
#include "world/CellGenerator.hpp"
#include <algorithm>
#include <queue>

namespace {
	constexpr int kBaseSize = 12;
	constexpr int kSizeGrowth = 2;
	constexpr int kMaxSize = 20;

	constexpr int kBaseStatusChance = 10;
	constexpr int kStatusChanceGrowth = 5;
	constexpr int kMaxStatusChance = 50;

	constexpr int kBaseEnemiesCount = 3;
	constexpr int kMaxEnemiesCount = 12;
	constexpr int kAlliesCount = 2;
	constexpr int kMaxFactoriesCount = 3;
	constexpr int kBaseSpawnInterval = 6;
	constexpr int kMinSpawnInterval = 2;

	constexpr int kMinEnemyDistance = 4;
	constexpr int kMaxAllyDistance = 3;
	constexpr int kAnyDistance = 1000;
	constexpr int kMinReachablePercent = 50;
	constexpr int kMaxAttempts = 100;
	constexpr int kFactorySize = 2;

	constexpr Point kSteps[] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
}

Level RandomLevelBuilder::build(int levelNumber, const Difficulty& difficulty) {
	if (levelNumber < 1) {
		throw std::invalid_argument("RandomLevelBuilder: номер уровня должен быть >= 1");
	}

	int size = std::min(kBaseSize + (levelNumber - 1) * kSizeGrowth, kMaxSize);
	int statusChance = std::min(kBaseStatusChance + levelNumber * kStatusChanceGrowth,
		kMaxStatusChance);
	int enemyRank = levelNumber + difficulty.getEnemyRankBonus();
	int enemiesCount = std::min(kBaseEnemiesCount + levelNumber, kMaxEnemiesCount);
	int factoriesCount = std::min(1 + (levelNumber - 1) / 2, kMaxFactoriesCount);
	int spawnInterval = std::max(kMinSpawnInterval, kBaseSpawnInterval - levelNumber);

	Field field(size, size);
	Point start{0, 0};
	std::set<Point> reachable;
	bool isGenerated = false;
	int attempts = 0;
	while (!isGenerated && attempts < kMaxAttempts) {
		++attempts;
		field = generateField(size, statusChance);
		start = Point{random_.nextInt(0, size - 1), random_.nextInt(0, size - 1)};
		if (field.isPassable(start)) {
			reachable = findReachable(field, start);
			int reachablePercent = static_cast<int>(reachable.size()) * 100 / (size * size);
			isGenerated = reachablePercent >= kMinReachablePercent;
		}
	}
	if (!isGenerated) {
		throw LevelError("не удалось сгенерировать случайный уровень");
	}

	reachable.erase(start);
	placeFactories(field, reachable, start, factoriesCount, enemyRank, spawnInterval);
	placeRobots(field, pickCells(reachable, start, kMinEnemyDistance, kAnyDistance),
		enemiesCount, enemyRank, true);
	placeRobots(field, pickCells(reachable, start, 1, kMaxAllyDistance), kAlliesCount,
		enemyRank, false);
	return Level{std::move(field), start};
}

Field RandomLevelBuilder::generateField(int size, int statusChancePercent) {
	Field field(size, size);
	CellGenerator generator(statusChancePercent);
	for (int y = 0; y < size; ++y) {
		for (int x = 0; x < size; ++x) {
			field.setCell(Point{x, y}, generator.generate());
		}
	}
	return field;
}

std::set<Point> RandomLevelBuilder::findReachable(const Field& field, Point start) const {
	std::set<Point> visited;
	std::queue<Point> queue;
	visited.insert(start);
	queue.push(start);

	while (!queue.empty()) {
		Point current = queue.front();
		queue.pop();
		for (const Point& step : kSteps) {
			Point next = current + step;
			if (field.isPassable(next) && visited.count(next) == 0) {
				visited.insert(next);
				queue.push(next);
			}
		}
	}
	return visited;
}

std::vector<Point> RandomLevelBuilder::pickCells(const std::set<Point>& cells, Point start,
		int minDistance, int maxDistance) const {
	std::vector<Point> result;
	for (const Point& cell : cells) {
		int distance = start.distanceTo(cell);
		if (distance >= minDistance && distance <= maxDistance) {
			result.push_back(cell);
		}
	}
	return result;
}

Point RandomLevelBuilder::takeRandomPoint(std::vector<Point>& points) {
	int index = random_.nextInt(0, static_cast<int>(points.size()) - 1);
	Point point = points[index];
	points[index] = points.back();
	points.pop_back();
	return point;
}

void RandomLevelBuilder::placeFactories(Field& field, const std::set<Point>& reachable,
		Point start, int count, int enemyRank, int spawnInterval) {
	std::vector<Point> candidates;
	for (const Point& cell : pickCells(reachable, start, kMinEnemyDistance, kAnyDistance)) {
		bool isInside = true;
		for (int dy = 0; dy < kFactorySize; ++dy) {
			for (int dx = 0; dx < kFactorySize; ++dx) {
				if (reachable.count(cell + Point{dx, dy}) == 0) {
					isInside = false;
				}
			}
		}
		if (isInside) {
			candidates.push_back(cell);
		}
	}

	int placed = 0;
	while (placed < count && !candidates.empty()) {
		Point topLeft = takeRandomPoint(candidates);
		if (field.spawnFactory(topLeft, presets_.createFactory(enemyRank, spawnInterval))) {
			++placed;
		}
	}
	if (placed == 0) {
		throw LevelError("на случайном уровне не нашлось места для завода");
	}
}

void RandomLevelBuilder::placeRobots(Field& field, std::vector<Point> cells, int count,
		int enemyRank, bool hostile) {
	int placed = 0;
	while (placed < count && !cells.empty()) {
		Point position = takeRandomPoint(cells);
		if (field.canPlaceRobotAt(position)) {
			if (hostile) {
				field.spawnRobot(position, presets_.createEnemy(enemyRank));
			}
			else {
				field.spawnRobot(position, presets_.createAlly());
			}
			++placed;
		}
	}
}
