#ifndef ROBOT_GAME_LEVELS_LEVEL_FILE_READER_HPP_
#define ROBOT_GAME_LEVELS_LEVEL_FILE_READER_HPP_

#include "entities/RobotPresets.hpp"
#include "game/Difficulty.hpp"
#include "levels/Level.hpp"
#include "world/Cell.hpp"
#include <fstream>
#include <string>
#include <vector>

class LevelFileReader {
public:
	Level read(const std::string& path, const Difficulty& difficulty);

private:
	RobotPresets presets_;

	int readHeaderValue(std::ifstream& file, const std::string& name, const std::string& path);
	std::vector<std::string> readGrid(std::ifstream& file, const std::string& path);
	Cell makeCell(char symbol, Point position, const std::string& path) const;
};

#endif
