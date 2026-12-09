#include "save/GameStateReader.hpp"
#include "save/SaveError.hpp"
#include "world/StatusLetters.hpp"
#include <sstream>

namespace {
	const std::string kHeader = "robot_game_save";
	constexpr int kSaveVersion = 1;
	constexpr int kNoInventory = -1;

	constexpr int kMaxLevel = 1000;
	constexpr int kMaxValue = 100000;
	constexpr int kMaxAbilities = 4;
	constexpr int kMaxStatuses = 20;
	constexpr int kMaxItems = 5;
	constexpr int kMaxParameters = 4;
	constexpr int kMaxCellCost = 9;

	constexpr int kLastTeam = 1;
	constexpr int kLastDifficulty = 2;
	constexpr int kLastModifier = 3;
	constexpr int kLastAbilityType = 3;
	constexpr int kLastStatusType = 5;
	constexpr int kLastItemType = 2;

	std::string readWord(std::istream& in, const std::string& what) {
		std::string word;
		if (!(in >> word)) {
			throw SaveError("файл оборвался, ожидалось: " + what);
		}
		return word;
	}

	void expectWord(std::istream& in, const std::string& expected) {
		std::string word = readWord(in, expected);
		if (word != expected) {
			throw SaveError("ожидалось \"" + expected + "\", а в файле \"" + word + "\"");
		}
	}

	int readNumber(std::istream& in, const std::string& what, int min, int max) {
		std::string word = readWord(in, what);
		std::istringstream stream(word);
		int value = 0;
		std::string extra;
		bool isNumber = (stream >> value) && !(stream >> extra);
		if (!isNumber || value < min || value > max) {
			throw SaveError("неверное значение \"" + word + "\" для поля \"" + what + "\"");
		}
		return value;
	}
}

GameState GameStateReader::read(const std::string& text) const {
	std::istringstream in(text);
	expectWord(in, kHeader);
	if (readNumber(in, "версия", 0, kMaxValue) != kSaveVersion) {
		throw SaveError("неподдерживаемая версия сохранения");
	}

	expectWord(in, "mode");
	std::string modeName = readWord(in, "режим");
	expectWord(in, "level");
	int levelNumber = readNumber(in, "номер уровня", 1, kMaxLevel);
	Difficulty difficulty = readDifficulty(in);

	expectWord(in, "turn");
	int remainingSpeed = readNumber(in, "оставшаяся скорость", 0, kMaxValue);
	bool abilityUsed = readNumber(in, "способность использована", 0, 1) == 1;

	Field field = readField(in);
	readFactories(in, field);
	readRobots(in, field);
	expectWord(in, "end");

	std::string extra;
	if (in >> extra) {
		throw SaveError("лишние данные после конца сохранения");
	}
	if (field.isPlayerDead()) {
		throw SaveError("в сохранении нет живого игрока");
	}
	const RobotStats& playerStats = field.getRobotAt(field.getPlayerPosition()).getStats();
	if (remainingSpeed > playerStats.speed) {
		throw SaveError("оставшаяся скорость больше скорости игрока");
	}

	return GameState{modeName, levelNumber, difficulty, remainingSpeed, abilityUsed,
		std::move(field)};
}

Difficulty GameStateReader::readDifficulty(std::istream& in) const {
	expectWord(in, "difficulty");
	int level = readNumber(in, "сложность", 0, kLastDifficulty);
	expectWord(in, "modifiers");
	int count = readNumber(in, "число модификаторов", 0, kLastModifier + 1);

	std::vector<Modifier> modifiers;
	for (int i = 0; i < count; ++i) {
		modifiers.push_back(static_cast<Modifier>(readNumber(in, "модификатор", 0,
			kLastModifier)));
	}
	return Difficulty(static_cast<DifficultyLevel>(level), modifiers);
}

Field GameStateReader::readField(std::istream& in) const {
	expectWord(in, "field");
	int width = readNumber(in, "ширина поля", 0, kMaxValue);
	int height = readNumber(in, "высота поля", 0, kMaxValue);
	Field field(width, height);

	expectWord(in, "cells");
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			field.setCell(Point{x, y}, readCell(readWord(in, "клетка")));
		}
	}
	return field;
}

Cell GameStateReader::readCell(const std::string& token) const {
	if (token == "#") {
		return Cell(TypeCell::IMPASSABLE, 1, {});
	}

	int cost = token[0] - '0';
	if (cost < 1 || cost > kMaxCellCost) {
		throw SaveError("неверная клетка \"" + token + "\"");
	}
	std::vector<StatusType> statuses;
	for (size_t i = 1; i < token.size(); ++i) {
		StatusType status;
		if (!letterToStatus(token[i], status)) {
			throw SaveError("неизвестный статус клетки в \"" + token + "\"");
		}
		statuses.push_back(status);
	}
	return Cell(TypeCell::PASSABLE, cost, statuses);
}

void GameStateReader::readFactories(std::istream& in, Field& field) const {
	expectWord(in, "factories");
	int count = readNumber(in, "число заводов", 0, field.getWidth() * field.getHeight());
	for (int i = 0; i < count; ++i) {
		expectWord(in, "factory");
		int x = readNumber(in, "x завода", 0, field.getWidth() - 1);
		int y = readNumber(in, "y завода", 0, field.getHeight() - 1);
		int hp = readNumber(in, "здоровье завода", 1, kMaxValue);
		int maxHp = readNumber(in, "макс. здоровье завода", 1, kMaxValue);
		int interval = readNumber(in, "интервал завода", 1, kMaxValue);
		int counter = readNumber(in, "счётчик завода", 0, kMaxValue);
		int enemyRank = readNumber(in, "ранг врагов завода", 1, kMaxLevel);
		expectWord(in, "stats");
		RobotStats enemyStats = readBaseStats(in);

		RobotFactory factory(maxHp, interval, enemyStats, enemyRank);
		factory.restoreState(hp, counter);
		if (!field.spawnFactory(Point{x, y}, factory)) {
			throw SaveError("завод в " + Point{x, y}.toString() + " стоит на занятом месте");
		}
	}
}

void GameStateReader::readRobots(std::istream& in, Field& field) const {
	expectWord(in, "robots");
	int count = readNumber(in, "число роботов", 1, field.getWidth() * field.getHeight());
	bool hasPlayer = false;
	for (int i = 0; i < count; ++i) {
		std::string kind = readWord(in, "player или robot");
		if (kind != "player" && kind != "robot") {
			throw SaveError("ожидалось player или robot, а в файле \"" + kind + "\"");
		}
		int x = readNumber(in, "x робота", 0, field.getWidth() - 1);
		int y = readNumber(in, "y робота", 0, field.getHeight() - 1);
		Robot robot = readRobot(in);

		bool isPlaced = false;
		if (kind == "player") {
			if (hasPlayer) {
				throw SaveError("в сохранении больше одного игрока");
			}
			if (robot.getStats().team != TypeRobot::FRIENDLY || !robot.hasInventory()) {
				throw SaveError("игрок должен быть союзным и с инвентарём");
			}
			hasPlayer = true;
			isPlaced = field.spawnPlayer(Point{x, y}, std::move(robot));
		}
		else {
			isPlaced = field.spawnRobot(Point{x, y}, std::move(robot));
		}
		if (!isPlaced) {
			throw SaveError("робот в " + Point{x, y}.toString() + " стоит на занятой клетке");
		}
	}
	if (!hasPlayer) {
		throw SaveError("в сохранении нет игрока");
	}
}

Robot GameStateReader::readRobot(std::istream& in) const {
	expectWord(in, "stats");
	RobotStats stats = readBaseStats(in);
	stats.hp = readNumber(in, "здоровье", 1, kMaxValue);
	stats.energy = readNumber(in, "энергия", 0, kMaxValue);
	stats.currentExp = readNumber(in, "опыт", 0, kMaxValue);
	stats.rank = readNumber(in, "ранг", 1, kMaxLevel);
	Robot robot(stats);
	robot.restoreStats(stats);

	expectWord(in, "abilities");
	int abilitiesCount = readNumber(in, "число способностей", 0, kMaxAbilities);
	for (int i = 0; i < abilitiesCount; ++i) {
		int type = readNumber(in, "тип способности", 0, kLastAbilityType);
		robot.addAbility(abilityFactory_.restore(static_cast<AbilityType>(type),
			readParameters(in)));
	}

	expectWord(in, "statuses");
	int statusesCount = readNumber(in, "число статусов", 0, kMaxStatuses);
	for (int i = 0; i < statusesCount; ++i) {
		int type = readNumber(in, "тип статуса", 0, kLastStatusType);
		robot.addStatus(statusFactory_.restore(static_cast<StatusType>(type),
			readParameters(in)));
	}

	expectWord(in, "inventory");
	int itemsCount = readNumber(in, "число предметов", kNoInventory, kMaxItems);
	if (itemsCount != kNoInventory) {
		robot.enableInventory();
	}
	for (int i = 0; i < itemsCount; ++i) {
		int type = readNumber(in, "тип предмета", 0, kLastItemType);
		robot.getInventory().addItem(itemFactory_.restore(static_cast<ItemType>(type),
			readParameters(in)));
	}
	return robot;
}

RobotStats GameStateReader::readBaseStats(std::istream& in) const {
	RobotStats stats{};
	stats.team = static_cast<TypeRobot>(readNumber(in, "команда", 0, kLastTeam));
	stats.maxHp = readNumber(in, "макс. здоровье", 1, kMaxValue);
	stats.damage = readNumber(in, "урон", 1, kMaxValue);
	stats.heal = readNumber(in, "лечение", 1, kMaxValue);
	stats.maxEnergy = readNumber(in, "макс. энергия", 1, kMaxValue);
	stats.needExp = readNumber(in, "нужный опыт", 1, kMaxValue);
	stats.speed = readNumber(in, "скорость", 1, kMaxValue);
	stats.visionRadius = readNumber(in, "радиус обзора", 1, kMaxValue);
	return stats;
}

std::vector<int> GameStateReader::readParameters(std::istream& in) const {
	int count = readNumber(in, "число параметров", 0, kMaxParameters);
	std::vector<int> parameters;
	for (int i = 0; i < count; ++i) {
		parameters.push_back(readNumber(in, "параметр", 1, kMaxValue));
	}
	return parameters;
}
