#ifndef ROBOT_GAME_VIEW_CONSOLE_VIEW_HPP_
#define ROBOT_GAME_VIEW_CONSOLE_VIEW_HPP_

#include "view/ConsoleRenderer.hpp"
#include "view/IGameView.hpp"
#include <string>

template <typename Style>
class ConsoleView : public IGameView {
public:
	void setControlsHelp(const std::string& text) override {
		controlsHelp_ = text;
	}

	void showGame(const Field& field, const VisibilityMap& visibility,
			const GameScreen& screen) override {
		renderer_.drawGame(style_.getTable(), field, visibility, screen, controlsHelp_);
	}

	void showMenu(const Menu& menu, const std::string& message) override {
		renderer_.drawMenu(menu, message, controlsHelp_);
	}

	std::string getStyleWarning() const {
		return style_.getWarning();
	}

private:
	Style style_;
	ConsoleRenderer renderer_;
	std::string controlsHelp_;
};

#endif
