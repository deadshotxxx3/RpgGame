#ifndef ROBOT_GAME_LEVELS_RANDOM_LEVEL_SOURCE_HPP_
#define ROBOT_GAME_LEVELS_RANDOM_LEVEL_SOURCE_HPP_

#include "game/Difficulty.hpp"
#include "levels/Level.hpp"
#include "levels/RandomLevelBuilder.hpp"
#include <string>

template <int kLevelsCount>
class RandomLevelSource {
	static_assert(kLevelsCount > 0, "количество уровней должно быть больше 0");

public:
	static std::string getModeName() { return "random"; }

	bool hasLevel(int number) const {
		return number >= 1 && number <= kLevelsCount;
	}

	std::string getLevelsText() const {
		return "из " + std::to_string(kLevelsCount);
	}

	Level createLevel(int number, const Difficulty& difficulty) {
		return builder_.build(number, difficulty);
	}

private:
	RandomLevelBuilder builder_;
};

#endif
