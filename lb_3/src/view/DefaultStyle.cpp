#include "view/DefaultStyle.hpp"

namespace {
	Appearance makeAppearance(char symbol, const std::string& colorName) {
		Appearance appearance;
		appearance.symbol = symbol;
		findColorCode(colorName, appearance.color);
		return appearance;
	}
}

DefaultStyle::DefaultStyle() {
	table_.setForAllModes(DrawObject::PLAYER, makeAppearance('P', "green"));
	table_.setForAllModes(DrawObject::ALLY, makeAppearance('A', "green"));
	table_.setForAllModes(DrawObject::ENEMY, makeAppearance('E', "red"));
	table_.setForAllModes(DrawObject::FACTORY, makeAppearance('F', "cyan"));
	table_.setForAllModes(DrawObject::FLOOR, makeAppearance('.', "none"));
	table_.setForAllModes(DrawObject::MEDIUM_FLOOR, makeAppearance('.', "yellow"));
	table_.setForAllModes(DrawObject::HARD_FLOOR, makeAppearance('.', "purple"));
	table_.setForAllModes(DrawObject::STATUS_CELL, makeAppearance('.', "blue_bg"));
	table_.setForAllModes(DrawObject::WALL, makeAppearance('#', "none"));
	table_.setForAllModes(DrawObject::KNOWN_WALL, makeAppearance('#', "gray"));
	table_.setForAllModes(DrawObject::UNKNOWN, makeAppearance(' ', "none"));

	table_.set(VisualizationMode::HIGHLIGHT_ENEMIES, DrawObject::ENEMY,
		makeAppearance('E', "red_bg"));
	table_.set(VisualizationMode::HIGHLIGHT_ENEMIES, DrawObject::FACTORY,
		makeAppearance('F', "red_bg"));
	table_.set(VisualizationMode::HIGHLIGHT_IMPASSABLE, DrawObject::WALL,
		makeAppearance('#', "gray_bg"));
}
