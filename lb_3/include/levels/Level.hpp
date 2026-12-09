#ifndef ROBOT_GAME_LEVELS_LEVEL_HPP_
#define ROBOT_GAME_LEVELS_LEVEL_HPP_

#include "world/Field.hpp"
#include "world/Point.hpp"

struct Level {
	Field field;
	Point playerStart;
};

#endif
