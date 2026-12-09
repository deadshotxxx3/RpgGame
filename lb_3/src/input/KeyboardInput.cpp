#include "input/KeyboardInput.hpp"

KeyboardInput::KeyboardInput(const KeyBindings& bindings) : bindings_(bindings) {}

GameCommand KeyboardInput::readCommand() {
	return bindings_.getCommand(reader_.readKey());
}
