#ifndef ROBOT_GAME_INPUT_KEY_BINDINGS_LOADER_HPP_
#define ROBOT_GAME_INPUT_KEY_BINDINGS_LOADER_HPP_

#include "input/KeyBindings.hpp"
#include <string>

class KeyBindingsLoader {
public:
	KeyBindings load(const std::string& path) const;
};

#endif
