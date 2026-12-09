#ifndef ROBOT_GAME_LEVELS_FIXED_LEVEL_SOURCE_HPP_
#define ROBOT_GAME_LEVELS_FIXED_LEVEL_SOURCE_HPP_

#include "game/Difficulty.hpp"
#include "levels/Level.hpp"
#include "levels/LevelFileReader.hpp"
#include <string>

class FixedLevelSource {
public:
	FixedLevelSource();

	static std::string getModeName() { return "fixed"; }
	bool hasLevel(int number) const;
	std::string getLevelsText() const;
	Level createLevel(int number, const Difficulty& difficulty);

private:
	int levelsCount_;
	LevelFileReader reader_;

	static std::string getLevelPath(int number);
};

#endif
