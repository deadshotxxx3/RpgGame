#ifndef ROBOT_GAME_GAME_DIFFICULTY_HPP_
#define ROBOT_GAME_GAME_DIFFICULTY_HPP_

#include "utils/RandomGenerator.hpp"
#include <string>
#include <vector>

enum class DifficultyLevel {
	EASY,
	NORMAL,
	HARD
};

enum class Modifier {
	ONE_ABILITY_PER_TURN,
	RANDOM_STATUS_EACH_TURN,
	KEEP_STATUSES_BETWEEN_LEVELS,
	NO_ABILITY_UPGRADES
};

class Difficulty {
public:
	Difficulty(DifficultyLevel level, const std::vector<Modifier>& modifiers);

	static Difficulty createWithRandomModifiers(DifficultyLevel level, RandomGenerator& random);
	static std::string getLevelName(DifficultyLevel level);
	static std::string getModifierName(Modifier modifier);

	DifficultyLevel getLevel() const { return level_; }
	const std::vector<Modifier>& getModifiers() const { return modifiers_; }
	bool hasModifier(Modifier modifier) const;
	int getEnemyRankBonus() const;
	std::string getName() const;
	std::vector<std::string> getModifierNames() const;

private:
	DifficultyLevel level_;
	std::vector<Modifier> modifiers_;
};

#endif
