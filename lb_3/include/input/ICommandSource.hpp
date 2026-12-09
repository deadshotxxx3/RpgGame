#ifndef ROBOT_GAME_INPUT_I_COMMAND_SOURCE_HPP_
#define ROBOT_GAME_INPUT_I_COMMAND_SOURCE_HPP_

#include "game/GameCommand.hpp"

class ICommandSource {
public:
	virtual ~ICommandSource() = default;

	virtual GameCommand readCommand() = 0;
};

#endif
