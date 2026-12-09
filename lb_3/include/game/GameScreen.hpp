#ifndef ROBOT_GAME_GAME_GAME_SCREEN_HPP_
#define ROBOT_GAME_GAME_GAME_SCREEN_HPP_

#include "game/Menu.hpp"
#include "game/VisualizationMode.hpp"
#include "world/Point.hpp"
#include <string>
#include <vector>

struct GameScreen {
	int levelNumber = 1;
	std::string levelsText;
	std::string difficultyName;
	std::vector<std::string> modifierNames;
	int remainingSpeed = 0;
	VisualizationMode mode = VisualizationMode::STANDARD;
	Point cursor{-1, -1};
	std::string message;
	Menu menu;
};

#endif
