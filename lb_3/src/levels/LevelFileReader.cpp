#include "levels/LevelFileReader.hpp"
#include "levels/LevelError.hpp"
#include "world/StatusLetters.hpp"
#include <fstream>
#include <sstream>

namespace {
	constexpr char kWall = '#';
	constexpr char kFloor = '.';
	constexpr char kMediumFloor = ',';
	constexpr char kHardFloor = ';';
	constexpr char kPlayer = 'P';
	constexpr char kEnemy = 'E';
	constexpr char kAlly = 'A';
	constexpr char kFactory = 'F';

	constexpr int kLowCost = 1;
	constexpr int kMediumCost = 2;
	constexpr int kHighCost = 3;
}

Level LevelFileReader::read(const std::string& path, const Difficulty& difficulty) {
	std::ifstream file(path);
	if (!file) {
		throw LevelError("файл уровня не найден: " + path);
	}

	int enemyRank = readHeaderValue(file, "enemy_rank", path);
	int spawnInterval = readHeaderValue(file, "factory_interval", path);
	std::vector<std::string> grid = readGrid(file, path);

	int height = static_cast<int>(grid.size());
	int width = static_cast<int>(grid[0].size());
	Field field(width, height);

	std::vector<Point> players;
	std::vector<Point> enemies;
	std::vector<Point> allies;
	std::vector<Point> factories;
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			char symbol = grid[y][x];
			Point position{x, y};
			if (symbol == kPlayer) {
				players.push_back(position);
			}
			else if (symbol == kEnemy) {
				enemies.push_back(position);
			}
			else if (symbol == kAlly) {
				allies.push_back(position);
			}
			else if (symbol == kFactory) {
				factories.push_back(position);
			}
			field.setCell(position, makeCell(symbol, position, path));
		}
	}

	if (players.size() != 1) {
		throw LevelError(path + ": на карте должен быть ровно один игрок P");
	}

	int rank = enemyRank + difficulty.getEnemyRankBonus();
	for (const Point& position : factories) {
		if (!field.spawnFactory(position, presets_.createFactory(rank, spawnInterval))) {
			throw LevelError(path + ": завод в " + position.toString() + " не помещается");
		}
	}
	for (const Point& position : enemies) {
		if (!field.spawnRobot(position, presets_.createEnemy(rank))) {
			throw LevelError(path + ": враг в " + position.toString() + " стоит на заводе");
		}
	}
	for (const Point& position : allies) {
		if (!field.spawnRobot(position, presets_.createAlly())) {
			throw LevelError(path + ": союзник в " + position.toString() + " стоит на заводе");
		}
	}
	if (!field.canPlaceRobotAt(players[0])) {
		throw LevelError(path + ": игрок стоит на заводе");
	}

	return Level{std::move(field), players[0]};
}

int LevelFileReader::readHeaderValue(std::ifstream& file, const std::string& name,
		const std::string& path) {
	std::string line;
	std::getline(file, line);
	std::istringstream stream(line);
	std::string word;
	int value = 0;
	std::string extra;
	bool isValid = (stream >> word >> value) && !(stream >> extra) && word == name && value > 0;
	if (!isValid) {
		throw LevelError(path + ": ожидалась строка \"" + name + " <число больше 0>\"");
	}
	return value;
}

std::vector<std::string> LevelFileReader::readGrid(std::ifstream& file, const std::string& path) {
	std::vector<std::string> grid;
	std::string line;
	while (std::getline(file, line)) {
		if (!line.empty() && line.back() == '\r') {
			line.pop_back();
		}
		if (!line.empty()) {
			grid.push_back(line);
		}
	}

	if (grid.empty()) {
		throw LevelError(path + ": в файле нет карты");
	}
	for (size_t i = 1; i < grid.size(); ++i) {
		if (grid[i].size() != grid[0].size()) {
			throw LevelError(path + ": строка карты " + std::to_string(i + 1) +
				" отличается по длине от первой");
		}
	}
	return grid;
}

Cell LevelFileReader::makeCell(char symbol, Point position, const std::string& path) const {
	if (symbol == kWall) {
		return Cell(TypeCell::IMPASSABLE, kLowCost, {});
	}
	if (symbol == kMediumFloor) {
		return Cell(TypeCell::PASSABLE, kMediumCost, {});
	}
	if (symbol == kHardFloor) {
		return Cell(TypeCell::PASSABLE, kHighCost, {});
	}

	bool isPlainFloor = symbol == kFloor || symbol == kPlayer || symbol == kEnemy ||
		symbol == kAlly || symbol == kFactory;
	if (isPlainFloor) {
		return Cell(TypeCell::PASSABLE, kLowCost, {});
	}

	StatusType status;
	if (letterToStatus(symbol, status)) {
		return Cell(TypeCell::PASSABLE, kLowCost, {status});
	}
	throw LevelError(path + ": неизвестный символ '" + std::string(1, symbol) + "' в клетке " +
		position.toString());
}
