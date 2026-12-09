#include "game/Menu.hpp"

Menu::Menu() : selected_(0), canCancel_(true) {}

Menu::Menu(const std::string& title, const std::vector<std::string>& options, bool canCancel,
		int selected)
	: title_(title), options_(options), selected_(0), canCancel_(canCancel) {
	if (selected >= 0 && selected < static_cast<int>(options_.size())) {
		selected_ = selected;
	}
}

MenuAction Menu::handle(GameCommand command) {
	int count = static_cast<int>(options_.size());
	if (count == 0) {
		return MenuAction::CANCELLED;
	}

	if (command == GameCommand::MOVE_UP) {
		selected_ = (selected_ + count - 1) % count;
	}
	else if (command == GameCommand::MOVE_DOWN) {
		selected_ = (selected_ + 1) % count;
	}
	else if (command == GameCommand::CONFIRM) {
		return MenuAction::CHOSEN;
	}
	else if (command == GameCommand::CANCEL && canCancel_) {
		return MenuAction::CANCELLED;
	}
	return MenuAction::NONE;
}
