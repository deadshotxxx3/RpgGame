#include "game/PlayerTurn.hpp"
#include <map>

namespace {
	constexpr Point kNoCursor{-1, -1};

	const AbilityType kAllAbilityTypes[] = {
		AbilityType::AREA_STRIKE,
		AbilityType::RANGED_STRIKE,
		AbilityType::HEAL,
		AbilityType::TELEPORT
	};

	const std::map<GameCommand, Point> kMoveSteps = {
		{GameCommand::MOVE_UP, Point{0, -1}},
		{GameCommand::MOVE_DOWN, Point{0, 1}},
		{GameCommand::MOVE_LEFT, Point{-1, 0}},
		{GameCommand::MOVE_RIGHT, Point{1, 0}}
	};
}

PlayerTurn::PlayerTurn(GameState& state, ILogger& logger)
	: state_(state), logger_(logger),
	mode_(Mode::NORMAL), menuPurpose_(MenuPurpose::USE_ABILITY),
	cursor_(kNoCursor), chosenAbility_(0), rewardedRank_(0),
	isTurnEndPending_(false) {
	rewardedRank_ = getPlayer().getStats().rank;
}

void PlayerTurn::startTurn() {
	state_.remainingSpeed = getPlayer().getStats().speed;
	state_.abilityUsedThisTurn = false;
}

void PlayerTurn::chooseStartAbility() {
	offeredAbilities_.clear();
	std::vector<std::string> options;
	for (AbilityType type : kAllAbilityTypes) {
		offeredAbilities_.push_back(type);
		options.push_back(abilityFactory_.create(type)->getDescription());
	}
	openMenu(MenuPurpose::START_ABILITY, Menu("Выберите стартовую способность:", options, false));
}

PlayerTurnResult PlayerTurn::handle(GameCommand command) {
	if (mode_ == Mode::MENU) {
		return handleMenu(command);
	}
	if (mode_ == Mode::AIMING) {
		return handleAiming(command);
	}
	return handleNormal(command);
}

bool PlayerTurn::isWaitingForChoice() const {
	return mode_ != Mode::NORMAL;
}

Point PlayerTurn::getCursor() const {
	if (mode_ == Mode::AIMING) {
		return cursor_;
	}
	return kNoCursor;
}

Robot& PlayerTurn::getPlayer() {
	return state_.field.getRobotAt(state_.field.getPlayerPosition());
}

void PlayerTurn::openMenu(MenuPurpose purpose, const Menu& menu) {
	menuPurpose_ = purpose;
	menu_ = menu;
	mode_ = Mode::MENU;
}

void PlayerTurn::closeMenu() {
	menu_ = Menu();
	mode_ = Mode::NORMAL;
}

void PlayerTurn::reportError(const std::string& text) {
	message_ = text;
	logger_.log(LogLevel::GAME_ERROR, "Игрок: " + text);
}

PlayerTurnResult PlayerTurn::handleNormal(GameCommand command) {
	auto move = kMoveSteps.find(command);
	if (move != kMoveSteps.end()) {
		return handleMove(move->second);
	}

	switch (command) {
		case GameCommand::ABILITY:
			openAbilityMenu();
			break;
		case GameCommand::ITEM:
			openItemMenu();
			break;
		case GameCommand::END_TURN:
			logger_.log(LogLevel::GAME_INFO, "Игрок завершил ход");
			return PlayerTurnResult::TURN_ENDED;
		case GameCommand::SAVE:
			return PlayerTurnResult::SAVE_REQUESTED;
		case GameCommand::LOAD:
			return PlayerTurnResult::LOAD_REQUESTED;
		case GameCommand::MENU:
			return PlayerTurnResult::MENU_REQUESTED;
		case GameCommand::UNKNOWN:
			message_ = "Эта клавиша не назначена ни на одну команду.";
			break;
		default:
			break;
	}
	return PlayerTurnResult::CONTINUE;
}

PlayerTurnResult PlayerTurn::handleMenu(GameCommand command) {
	MenuAction action = menu_.handle(command);
	if (action == MenuAction::CANCELLED) {
		closeMenu();
		message_ = "Выбор отменён.";
	}
	else if (action == MenuAction::CHOSEN) {
		int index = menu_.getSelected();
		closeMenu();
		return applyMenuChoice(index);
	}
	return PlayerTurnResult::CONTINUE;
}

PlayerTurnResult PlayerTurn::handleAiming(GameCommand command) {
	auto move = kMoveSteps.find(command);
	if (move != kMoveSteps.end()) {
		Point next = cursor_ + move->second;
		if (state_.field.isWithinBounds(next)) {
			cursor_ = next;
			updateAimMessage();
		}
		else {
			message_ = "Курсор не может выйти за границу поля.";
		}
	}
	else if (command == GameCommand::CONFIRM) {
		Point target = cursor_;
		mode_ = Mode::NORMAL;
		cursor_ = kNoCursor;
		return useAbility(chosenAbility_, target);
	}
	else if (command == GameCommand::CANCEL) {
		mode_ = Mode::NORMAL;
		cursor_ = kNoCursor;
		message_ = "Способность отменена.";
	}
	return PlayerTurnResult::CONTINUE;
}

PlayerTurnResult PlayerTurn::handleMove(Point step) {
	Point from = state_.field.getPlayerPosition();
	Point to = from + step;
	std::string target = describeTarget(to);
	bool hadCellStatuses = state_.field.hasCellStatuses(to);

	MoveStepResult result = state_.field.moveRobotStep(from, step, state_.remainingSpeed);
	if (result == MoveStepResult::MOVED) {
		message_.clear();
		logger_.log(LogLevel::GAME_INFO, "Игрок переместился из " + from.toString() + " в " +
			to.toString());
		if (hadCellStatuses) {
			message_ = "На клетке были статусы, они подействовали на вас.";
			logger_.log(LogLevel::GAME_INFO, "На игрока подействовали статусы клетки " +
				to.toString());
		}
		return finishAction(false);
	}
	if (result == MoveStepResult::INTERACTED) {
		message_ = "Игрок " + target + ". Ход окончен.";
		logger_.log(LogLevel::GAME_INFO, "Игрок " + target);
		return finishAction(true);
	}

	if (result == MoveStepResult::SLOWED) {
		reportError("замедлен и не может двигаться в этот ход");
	}
	else if (result == MoveStepResult::OUT_OF_BOUNDS) {
		reportError("попытка выйти за границу поля в " + to.toString());
	}
	else if (result == MoveStepResult::NOT_ENOUGH_SPEED) {
		reportError("не хватает скорости, чтобы пройти в " + to.toString());
	}
	else {
		reportError("попытка пройти на непроходимую клетку " + to.toString());
	}
	return PlayerTurnResult::CONTINUE;
}

PlayerTurnResult PlayerTurn::applyMenuChoice(int index) {
	switch (menuPurpose_) {
		case MenuPurpose::START_ABILITY:
			getPlayer().addAbility(abilityFactory_.create(offeredAbilities_[index]));
			message_ = "Игра началась! Уничтожьте всех врагов и заводы.";
			logger_.log(LogLevel::GAME_INFO, "Игрок выбрал стартовую способность: " +
				getPlayer().getAbility(0).getDescription());
			return PlayerTurnResult::CONTINUE;
		case MenuPurpose::USE_ABILITY:
			return prepareAbility(index);
		case MenuPurpose::USE_ITEM:
			return useItem(index);
		case MenuPurpose::RANK_REWARD:
			return applyReward(index);
	}
	return PlayerTurnResult::CONTINUE;
}

void PlayerTurn::openAbilityMenu() {
	bool onlyOneAbility = state_.difficulty.hasModifier(Modifier::ONE_ABILITY_PER_TURN);
	if (onlyOneAbility && state_.abilityUsedThisTurn) {
		reportError("способность в этот ход уже использована (модификатор сложности)");
		return;
	}

	Robot& player = getPlayer();
	std::vector<std::string> options;
	for (int i = 0; i < player.getAbilityCount(); ++i) {
		options.push_back(player.getAbility(i).getDescription());
	}
	openMenu(MenuPurpose::USE_ABILITY, Menu("Выберите способность:", options, true));
}

void PlayerTurn::openItemMenu() {
	const Inventory& inventory = getPlayer().getInventory();
	if (inventory.getItemCount() == 0) {
		reportError("попытка использовать предмет, но инвентарь пуст");
		return;
	}

	std::vector<std::string> options;
	for (int i = 0; i < inventory.getItemCount(); ++i) {
		options.push_back(inventory.getItem(i).getName());
	}
	openMenu(MenuPurpose::USE_ITEM, Menu("Выберите предмет:", options, true));
}

bool PlayerTurn::openRewardMenu() {
	Robot& player = getPlayer();
	offeredAbilities_.clear();
	std::vector<std::string> options;
	for (AbilityType type : kAllAbilityTypes) {
		if (!player.hasAbility(type)) {
			offeredAbilities_.push_back(type);
			options.push_back("Изучить: " + abilityFactory_.create(type)->getDescription());
		}
	}

	std::string title = "Новый ранг " + std::to_string(rewardedRank_) + "! Выберите награду:";
	if (state_.difficulty.hasModifier(Modifier::NO_ABILITY_UPGRADES)) {
		title += " (улучшать способности нельзя)";
	}
	else {
		for (int i = 0; i < player.getAbilityCount(); ++i) {
			options.push_back("Улучшить: " + player.getAbility(i).getDescription());
		}
	}

	if (options.empty()) {
		message_ = "Новый ранг " + std::to_string(rewardedRank_) +
			"! Все способности изучены, а улучшать их нельзя.";
		return false;
	}
	openMenu(MenuPurpose::RANK_REWARD, Menu(title, options, false));
	return true;
}

PlayerTurnResult PlayerTurn::prepareAbility(int index) {
	Point position = state_.field.getPlayerPosition();
	if (!getPlayer().getAbility(index).needsTarget()) {
		return useAbility(index, position);
	}

	chosenAbility_ = index;
	cursor_ = position;
	mode_ = Mode::AIMING;
	updateAimMessage();
	return PlayerTurnResult::CONTINUE;
}

PlayerTurnResult PlayerTurn::useAbility(int index, Point target) {
	Robot& player = getPlayer();
	std::string name = "«" + player.getAbility(index).getDescription() + "»";
	AbilityResult result = player.useAbility(index, state_.field, state_.field.getPlayerPosition(),
		target);

	if (result == AbilityResult::USED) {
		state_.abilityUsedThisTurn = true;
		message_ = "Способность применена.";
		logger_.log(LogLevel::GAME_INFO, "Игрок применил способность " + name + " на клетку " +
			target.toString());
		return finishAction(false);
	}

	if (result == AbilityResult::NOT_ENOUGH_ENERGY) {
		reportError("не хватает энергии на способность " + name);
	}
	else if (result == AbilityResult::OVERLOADED) {
		reportError("перегрузка, способность " + name + " не сработала, перегрузка снята");
	}
	else {
		reportError("нелегитимная цель " + target.toString() + " для способности " + name);
	}
	return PlayerTurnResult::CONTINUE;
}

PlayerTurnResult PlayerTurn::useItem(int index) {
	Robot& player = getPlayer();
	std::string name = player.getInventory().getItem(index).getName();
	player.getInventory().useItem(index, player);
	message_ = "Использовано: " + name;
	logger_.log(LogLevel::GAME_INFO, "Игрок использовал предмет «" + name + "»");
	return PlayerTurnResult::CONTINUE;
}

PlayerTurnResult PlayerTurn::applyReward(int index) {
	Robot& player = getPlayer();
	int newAbilitiesCount = static_cast<int>(offeredAbilities_.size());
	if (index < newAbilitiesCount) {
		player.addAbility(abilityFactory_.create(offeredAbilities_[index]));
		logger_.log(LogLevel::GAME_INFO, "Игрок изучил способность: " +
			player.getAbility(player.getAbilityCount() - 1).getDescription());
	}
	else {
		int abilityIndex = index - newAbilitiesCount;
		player.upgradeAbility(abilityIndex);
		logger_.log(LogLevel::GAME_INFO, "Игрок улучшил способность: " +
			player.getAbility(abilityIndex).getDescription());
	}
	message_ = "Награда получена.";
	return checkRankUp();
}

PlayerTurnResult PlayerTurn::finishAction(bool endsTurn) {
	isTurnEndPending_ = endsTurn;
	return checkRankUp();
}

PlayerTurnResult PlayerTurn::checkRankUp() {
	bool isMenuOpened = false;
	while (!isMenuOpened && rewardedRank_ < getPlayer().getStats().rank) {
		++rewardedRank_;
		logger_.log(LogLevel::GAME_INFO, "Игрок повысил ранг до " + std::to_string(rewardedRank_));
		isMenuOpened = openRewardMenu();
	}

	if (isMenuOpened || !isTurnEndPending_) {
		return PlayerTurnResult::CONTINUE;
	}
	isTurnEndPending_ = false;
	return PlayerTurnResult::TURN_ENDED;
}

std::string PlayerTurn::describeTarget(Point target) const {
	const Field& field = state_.field;
	if (field.isPartOfAnyFactory(target)) {
		return "атаковал завод в " + target.toString();
	}
	if (field.hasRobotAt(target)) {
		if (field.getRobotAt(target).getStats().team == TypeRobot::HOSTILE) {
			return "атаковал врага в " + target.toString();
		}
		return "вылечил союзника в " + target.toString();
	}
	return "";
}

void PlayerTurn::updateAimMessage() {
	int distance = state_.field.getPlayerPosition().distanceTo(cursor_);
	message_ = "Выберите цель курсором. Цель: " + cursor_.toString() + ", расстояние " +
		std::to_string(distance);
}
