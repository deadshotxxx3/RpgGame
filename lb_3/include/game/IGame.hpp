#ifndef ROBOT_GAME_GAME_I_GAME_HPP_
#define ROBOT_GAME_GAME_I_GAME_HPP_

#include "game/GameExit.hpp"
#include "game/GameState.hpp"
#include <string>

class IGame {
public:
	virtual ~IGame() = default;

	virtual GameExit run() = 0;
	virtual const GameState& getState() const = 0;
	virtual void setMessage(const std::string& message) = 0;
};

#endif
