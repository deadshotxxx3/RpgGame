#include "input/KeyBindings.hpp"
#include "utils/ConfigError.hpp"
#include <set>
#include <vector>

namespace {
	struct CommandInfo {
		GameCommand command;
		std::string name;
		std::string title;
		char defaultKey;
	};

	const std::vector<CommandInfo> kCommands = {
		{GameCommand::MOVE_UP, "move_up", "вверх", 'w'},
		{GameCommand::MOVE_DOWN, "move_down", "вниз", 's'},
		{GameCommand::MOVE_LEFT, "move_left", "влево", 'a'},
		{GameCommand::MOVE_RIGHT, "move_right", "вправо", 'd'},
		{GameCommand::CONFIRM, "confirm", "подтвердить", 'f'},
		{GameCommand::CANCEL, "cancel", "отмена", 'c'},
		{GameCommand::ABILITY, "ability", "способность", 'q'},
		{GameCommand::ITEM, "item", "предмет", 'i'},
		{GameCommand::END_TURN, "end_turn", "конец хода", 'e'},
		{GameCommand::SWITCH_VIEW, "switch_view", "режим отображения", 'v'},
		{GameCommand::SAVE, "save", "сохранить", 'k'},
		{GameCommand::LOAD, "load", "загрузить", 'l'},
		{GameCommand::MENU, "menu", "выйти в меню", 'm'}
	};

	constexpr int kCommandsPerLine = 6;
}

KeyBindings::KeyBindings() {
	for (const CommandInfo& info : kCommands) {
		keys_[info.command] = info.defaultKey;
	}
}

KeyBindings::KeyBindings(const std::map<GameCommand, char>& keys) : keys_(keys) {
	std::set<char> usedKeys;
	for (const CommandInfo& info : kCommands) {
		auto it = keys_.find(info.command);
		if (it == keys_.end()) {
			throw ConfigError("команде " + info.name + " не назначена клавиша");
		}
		if (usedKeys.count(it->second) > 0) {
			throw ConfigError(std::string("клавиша '") + it->second +
				"' назначена на несколько команд");
		}
		usedKeys.insert(it->second);
	}
	if (keys_.size() != kCommands.size()) {
		throw ConfigError("в управлении есть лишние команды");
	}
}

GameCommand KeyBindings::getCommand(char key) const {
	for (const auto& pair : keys_) {
		if (pair.second == key) {
			return pair.first;
		}
	}
	return GameCommand::UNKNOWN;
}

char KeyBindings::getKey(GameCommand command) const {
	return keys_.at(command);
}

std::string KeyBindings::describe() const {
	std::string text = "Управление: ";
	int count = 0;
	for (const CommandInfo& info : kCommands) {
		if (count > 0 && count % kCommandsPerLine == 0) {
			text += "\n             ";
		}
		else if (count > 0) {
			text += ", ";
		}
		text += std::string(1, getKey(info.command)) + " - " + info.title;
		++count;
	}
	return text;
}

bool KeyBindings::findCommand(const std::string& name, GameCommand& command) {
	for (const CommandInfo& info : kCommands) {
		if (info.name == name) {
			command = info.command;
			return true;
		}
	}
	return false;
}
