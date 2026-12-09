#ifndef ROBOT_GAME_INPUT_KEYBOARD_INPUT_HPP_
#define ROBOT_GAME_INPUT_KEYBOARD_INPUT_HPP_

#include "input/ICommandSource.hpp"
#include "input/KeyBindings.hpp"
#include "input/KeyReader.hpp"

class KeyboardInput : public ICommandSource {
public:
	explicit KeyboardInput(const KeyBindings& bindings);

	GameCommand readCommand() override;

private:
	KeyReader reader_;
	KeyBindings bindings_;
};

#endif
