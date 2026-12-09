#ifndef ROBOT_GAME_APP_APPLICATION_HPP_
#define ROBOT_GAME_APP_APPLICATION_HPP_

#include "game/Difficulty.hpp"
#include "game/GameExit.hpp"
#include "game/GameState.hpp"
#include "game/IGame.hpp"
#include "game/Menu.hpp"
#include "input/ICommandSource.hpp"
#include "logging/ILogger.hpp"
#include "save/SaveSystem.hpp"
#include "utils/RandomGenerator.hpp"
#include "view/IGameView.hpp"
#include <memory>
#include <string>

class Application {
public:
	Application(ICommandSource& input, IGameView& view, ILogger& logger);

	void addMessage(const std::string& message);
	void run();

private:
	enum class MainMenuItem {
		CONTINUE,
		NEW_GAME,
		LOAD_GAME,
		LOG_SETTINGS,
		EXIT
	};

	enum class LoadResult {
		LOADED,
		FAILED,
		CANCELLED
	};

	ICommandSource& input_;
	IGameView& view_;
	ILogger& logger_;
	SaveSystem saveSystem_;
	RandomGenerator random_;
	std::unique_ptr<IGame> currentGame_;
	std::string message_;

	int runMenu(const Menu& menu, const std::string& message);
	MainMenuItem chooseMainMenuItem();
	void startNewGame();
	std::unique_ptr<IGame> createNewGame(int mode, const Difficulty& difficulty);
	std::unique_ptr<IGame> createLoadedGame(GameState state);
	void playCurrentGame();
	void saveCurrentGame();
	LoadResult loadGame();
	int chooseSlot(const std::string& title);
	void showGameResult(GameExit exit);
	void changeLogSettings();
};

#endif
