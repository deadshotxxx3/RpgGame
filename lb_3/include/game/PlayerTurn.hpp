#ifndef ROBOT_GAME_GAME_PLAYER_TURN_HPP_
#define ROBOT_GAME_GAME_PLAYER_TURN_HPP_

#include "abilities/AbilityFactory.hpp"
#include "abilities/AbilityType.hpp"
#include "game/GameCommand.hpp"
#include "game/GameState.hpp"
#include "game/Menu.hpp"
#include "logging/ILogger.hpp"
#include "world/Point.hpp"
#include <string>
#include <vector>

enum class PlayerTurnResult {
	CONTINUE,
	TURN_ENDED,
	SAVE_REQUESTED,
	LOAD_REQUESTED,
	MENU_REQUESTED
};

class PlayerTurn {
public:
	PlayerTurn(GameState& state, ILogger& logger);

	void startTurn();
	void chooseStartAbility();
	PlayerTurnResult handle(GameCommand command);
	bool isWaitingForChoice() const;

	const Menu& getMenu() const { return menu_; }
	Point getCursor() const;
	const std::string& getMessage() const { return message_; }
	void setMessage(const std::string& message) { message_ = message; }

private:
	enum class Mode {
		NORMAL,
		MENU,
		AIMING
	};

	enum class MenuPurpose {
		START_ABILITY,
		USE_ABILITY,
		USE_ITEM,
		RANK_REWARD
	};

	GameState& state_;
	ILogger& logger_;
	AbilityFactory abilityFactory_;

	Mode mode_;
	MenuPurpose menuPurpose_;
	Menu menu_;
	std::vector<AbilityType> offeredAbilities_;
	Point cursor_;
	int chosenAbility_;
	int rewardedRank_;
	bool isTurnEndPending_;
	std::string message_;

	Robot& getPlayer();
	void openMenu(MenuPurpose purpose, const Menu& menu);
	void closeMenu();
	void reportError(const std::string& text);

	PlayerTurnResult handleNormal(GameCommand command);
	PlayerTurnResult handleMenu(GameCommand command);
	PlayerTurnResult handleAiming(GameCommand command);
	PlayerTurnResult handleMove(Point step);
	PlayerTurnResult applyMenuChoice(int index);

	void openAbilityMenu();
	void openItemMenu();
	bool openRewardMenu();
	PlayerTurnResult prepareAbility(int index);
	PlayerTurnResult useAbility(int index, Point target);
	PlayerTurnResult useItem(int index);
	PlayerTurnResult applyReward(int index);
	PlayerTurnResult finishAction(bool endsTurn);
	PlayerTurnResult checkRankUp();

	std::string describeTarget(Point target) const;
	void updateAimMessage();
};

#endif
