#ifndef ROBOT_GAME_VIEW_I_GAME_VIEW_HPP_
#define ROBOT_GAME_VIEW_I_GAME_VIEW_HPP_

#include "game/GameScreen.hpp"
#include "game/Menu.hpp"
#include "world/Field.hpp"
#include "world/VisibilityMap.hpp"
#include <string>

class IGameView {
public:
	virtual ~IGameView() = default;

	virtual void setControlsHelp(const std::string& text) = 0;
	virtual void showGame(const Field& field, const VisibilityMap& visibility,
		const GameScreen& screen) = 0;
	virtual void showMenu(const Menu& menu, const std::string& message) = 0;
};

#endif
