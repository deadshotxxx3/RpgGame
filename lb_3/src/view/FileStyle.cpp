#include "view/FileStyle.hpp"
#include "utils/ConfigError.hpp"
#include "utils/DataPath.hpp"
#include "view/DefaultStyle.hpp"
#include <cctype>
#include <fstream>
#include <map>
#include <sstream>

namespace {
	const std::string kStyleFile = "config/style.txt";
	const std::string kAllModes = "all";
	const std::string kSpaceSymbol = "space";
	constexpr char kCommentSymbol = '#';

	const std::map<std::string, VisualizationMode> kModes = {
		{"standard", VisualizationMode::STANDARD},
		{"enemies", VisualizationMode::HIGHLIGHT_ENEMIES},
		{"impassable", VisualizationMode::HIGHLIGHT_IMPASSABLE},
		{"statuses", VisualizationMode::HIGHLIGHT_STATUS_CELLS}
	};

	const std::map<std::string, DrawObject> kObjects = {
		{"player", DrawObject::PLAYER},
		{"ally", DrawObject::ALLY},
		{"enemy", DrawObject::ENEMY},
		{"factory", DrawObject::FACTORY},
		{"floor", DrawObject::FLOOR},
		{"medium_floor", DrawObject::MEDIUM_FLOOR},
		{"hard_floor", DrawObject::HARD_FLOOR},
		{"status_cell", DrawObject::STATUS_CELL},
		{"wall", DrawObject::WALL},
		{"known_wall", DrawObject::KNOWN_WALL},
		{"unknown", DrawObject::UNKNOWN}
	};
}

FileStyle::FileStyle() : table_(DefaultStyle().getTable()) {
	try {
		table_ = readTable(dataPath(kStyleFile));
	}
	catch (const ConfigError& error) {
		warning_ = "Ошибка в файле стиля " + kStyleFile + ": " + error.what() +
			". Используется стандартное отображение.";
	}
}

StyleTable FileStyle::readTable(const std::string& path) const {
	std::ifstream file(path);
	if (!file) {
		throw ConfigError("файл не найден");
	}

	StyleTable table = DefaultStyle().getTable();
	std::string line;
	int lineNumber = 0;
	while (std::getline(file, line)) {
		++lineNumber;
		try {
			applyLine(table, line);
		}
		catch (const ConfigError& error) {
			throw ConfigError("строка " + std::to_string(lineNumber) + ": " + error.what());
		}
	}
	return table;
}

void FileStyle::applyLine(StyleTable& table, const std::string& line) const {
	std::istringstream stream(line);
	std::string modeName;
	if (!(stream >> modeName) || modeName[0] == kCommentSymbol) {
		return;
	}

	std::string objectName;
	std::string symbolText;
	std::string colorName;
	std::string extra;
	if (!(stream >> objectName >> symbolText >> colorName) || (stream >> extra)) {
		throw ConfigError("ожидалось \"режим объект символ цвет\"");
	}

	auto object = kObjects.find(objectName);
	if (object == kObjects.end()) {
		throw ConfigError("неизвестный объект " + objectName);
	}

	Appearance appearance;
	if (symbolText == kSpaceSymbol) {
		appearance.symbol = ' ';
	}
	else if (symbolText.size() == 1 && std::isgraph(static_cast<unsigned char>(symbolText[0]))) {
		appearance.symbol = symbolText[0];
	}
	else {
		throw ConfigError("символ должен быть одним латинским знаком или словом space");
	}
	if (!findColorCode(colorName, appearance.color)) {
		throw ConfigError("неизвестный цвет " + colorName);
	}

	if (modeName == kAllModes) {
		table.setForAllModes(object->second, appearance);
		return;
	}
	auto mode = kModes.find(modeName);
	if (mode == kModes.end()) {
		throw ConfigError("неизвестный режим " + modeName);
	}
	table.set(mode->second, object->second, appearance);
}
