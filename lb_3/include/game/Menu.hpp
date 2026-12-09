#ifndef ROBOT_GAME_GAME_MENU_HPP_
#define ROBOT_GAME_GAME_MENU_HPP_

#include "game/GameCommand.hpp"
#include <string>
#include <vector>

enum class MenuAction {
	NONE,
	CHOSEN,
	CANCELLED
};

class Menu {
public:
	Menu();
	Menu(const std::string& title, const std::vector<std::string>& options, bool canCancel,
		int selected = 0);

	const std::string& getTitle() const { return title_; }
	const std::vector<std::string>& getOptions() const { return options_; }
	int getSelected() const { return selected_; }
	bool canCancel() const { return canCancel_; }
	bool isEmpty() const { return options_.empty(); }

	MenuAction handle(GameCommand command);

private:
	std::string title_;
	std::vector<std::string> options_;
	int selected_;
	bool canCancel_;
};

#endif
