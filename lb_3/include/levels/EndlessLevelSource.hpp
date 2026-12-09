#ifndef ROBOT_GAME_LEVELS_ENDLESS_LEVEL_SOURCE_HPP_
#define ROBOT_GAME_LEVELS_ENDLESS_LEVEL_SOURCE_HPP_

#include "game/Difficulty.hpp"
#include "levels/Level.hpp"
#include "levels/RandomLevelBuilder.hpp"
#include <string>

class EndlessLevelSource {
public:
	static std::string getModeName() { return "endless"; }
	bool hasLevel(int number) const { return number >= 1; }
	std::string getLevelsText() const { return "(бесконечный режим)"; }
	Level createLevel(int number, const Difficulty& difficulty);

private:
	RandomLevelBuilder builder_;
};

#endif
