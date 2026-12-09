#ifndef ROBOT_GAME_INPUT_KEY_BINDINGS_HPP_
#define ROBOT_GAME_INPUT_KEY_BINDINGS_HPP_

#include "game/GameCommand.hpp"
#include <map>
#include <string>

class KeyBindings {
public:
	KeyBindings();
	explicit KeyBindings(const std::map<GameCommand, char>& keys);

	GameCommand getCommand(char key) const;
	char getKey(GameCommand command) const;
	std::string describe() const;

	static bool findCommand(const std::string& name, GameCommand& command);

private:
	std::map<GameCommand, char> keys_;
};

#endif
