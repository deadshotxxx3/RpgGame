#include "input/KeyBindingsLoader.hpp"
#include "utils/ConfigError.hpp"
#include <cctype>
#include <fstream>
#include <map>
#include <sstream>

namespace {
	constexpr char kCommentSymbol = '#';
}

KeyBindings KeyBindingsLoader::load(const std::string& path) const {
	std::ifstream file(path);
	if (!file) {
		throw ConfigError("файл " + path + " не найден");
	}

	std::map<GameCommand, char> keys;
	std::string line;
	int lineNumber = 0;
	while (std::getline(file, line)) {
		++lineNumber;
		std::istringstream stream(line);
		std::string name;
		std::string key;
		std::string extra;
		bool isEmpty = !(stream >> name) || name[0] == kCommentSymbol;
		if (!isEmpty) {
			std::string where = "строка " + std::to_string(lineNumber) + ": ";
			if (!(stream >> key) || (stream >> extra)) {
				throw ConfigError(where + "ожидалось \"команда клавиша\"");
			}

			unsigned char symbol = static_cast<unsigned char>(key[0]);
			if (key.size() != 1 || !std::isgraph(symbol)) {
				throw ConfigError(where + "клавиша должна быть одним латинским символом");
			}

			GameCommand command;
			if (!KeyBindings::findCommand(name, command)) {
				throw ConfigError(where + "неизвестная команда " + name);
			}
			if (keys.count(command) > 0) {
				throw ConfigError("на команду " + name + " назначено несколько клавиш");
			}
			keys[command] = static_cast<char>(std::tolower(symbol));
		}
	}
	return KeyBindings(keys);
}
