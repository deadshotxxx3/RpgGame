#ifndef ROBOT_GAME_VIEW_STYLE_TABLE_HPP_
#define ROBOT_GAME_VIEW_STYLE_TABLE_HPP_

#include "game/VisualizationMode.hpp"
#include <string>

enum class DrawObject {
	PLAYER,
	ALLY,
	ENEMY,
	FACTORY,
	FLOOR,
	MEDIUM_FLOOR,
	HARD_FLOOR,
	STATUS_CELL,
	WALL,
	KNOWN_WALL,
	UNKNOWN
};

constexpr int kDrawObjectsCount = 11;

struct Appearance {
	char symbol = ' ';
	std::string color;
};

class StyleTable {
public:
	void set(VisualizationMode mode, DrawObject object, const Appearance& appearance);
	void setForAllModes(DrawObject object, const Appearance& appearance);
	const Appearance& get(VisualizationMode mode, DrawObject object) const;

private:
	Appearance table_[kVisualizationModesCount][kDrawObjectsCount];
};

bool findColorCode(const std::string& name, std::string& code);

#endif
