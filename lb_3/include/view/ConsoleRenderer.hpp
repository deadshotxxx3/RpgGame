#ifndef ROBOT_GAME_VIEW_CONSOLE_RENDERER_HPP_
#define ROBOT_GAME_VIEW_CONSOLE_RENDERER_HPP_

#include "game/GameScreen.hpp"
#include "game/Menu.hpp"
#include "view/StyleTable.hpp"
#include "world/Field.hpp"
#include "world/VisibilityMap.hpp"
#include <string>
#include <vector>

class ConsoleRenderer {
public:
	void drawGame(const StyleTable& style, const Field& field, const VisibilityMap& visibility,
		const GameScreen& screen, const std::string& controlsHelp) const;
	void drawMenu(const Menu& menu, const std::string& message,
		const std::string& controlsHelp) const;

private:
	void clearScreen() const;
	void printMenuOptions(const Menu& menu) const;
	std::string drawCell(const StyleTable& style, const Field& field,
		const VisibilityMap& visibility, const GameScreen& screen, Point position) const;
	DrawObject chooseObject(const Field& field, const VisibilityMap& visibility,
		VisualizationMode mode, Point position) const;
	DrawObject chooseGroundObject(const Field& field, VisualizationMode mode,
		Point position) const;

	std::vector<std::string> buildSidePanel(const Field& field, const VisibilityMap& visibility,
		const GameScreen& screen) const;
	std::vector<std::string> buildPlayerLines(const Robot& player) const;
	std::vector<std::string> buildNearbyLines(const Field& field,
		const VisibilityMap& visibility) const;
	std::string formatRobotLine(Point position, const Robot& robot) const;
	std::string formatStatuses(const Robot& robot) const;
};

#endif
