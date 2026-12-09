#include "view/StyleTable.hpp"
#include <map>

namespace {
	const std::map<std::string, std::string> kColors = {
		{"none", ""},
		{"red", "\033[31m"},
		{"green", "\033[32m"},
		{"yellow", "\033[33m"},
		{"blue", "\033[34m"},
		{"purple", "\033[35m"},
		{"cyan", "\033[36m"},
		{"white", "\033[37m"},
		{"gray", "\033[90m"},
		{"red_bg", "\033[41m"},
		{"green_bg", "\033[42m"},
		{"yellow_bg", "\033[43m"},
		{"blue_bg", "\033[44m"},
		{"purple_bg", "\033[45m"},
		{"cyan_bg", "\033[46m"},
		{"gray_bg", "\033[100m"}
	};
}

void StyleTable::set(VisualizationMode mode, DrawObject object, const Appearance& appearance) {
	table_[static_cast<int>(mode)][static_cast<int>(object)] = appearance;
}

void StyleTable::setForAllModes(DrawObject object, const Appearance& appearance) {
	for (int mode = 0; mode < kVisualizationModesCount; ++mode) {
		set(static_cast<VisualizationMode>(mode), object, appearance);
	}
}

const Appearance& StyleTable::get(VisualizationMode mode, DrawObject object) const {
	return table_[static_cast<int>(mode)][static_cast<int>(object)];
}

bool findColorCode(const std::string& name, std::string& code) {
	auto it = kColors.find(name);
	if (it == kColors.end()) {
		return false;
	}
	code = it->second;
	return true;
}
