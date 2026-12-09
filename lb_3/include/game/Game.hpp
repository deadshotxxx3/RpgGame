#ifndef ROBOT_GAME_GAME_GAME_HPP_
#define ROBOT_GAME_GAME_GAME_HPP_

#include "entities/RobotPresets.hpp"
#include "game/ComputerTurns.hpp"
#include "game/GameState.hpp"
#include "game/IGame.hpp"
#include "game/PlayerTurn.hpp"
#include "game/VisualizationMode.hpp"
#include "input/ICommandSource.hpp"
#include "levels/Level.hpp"
#include "levels/LevelError.hpp"
#include "logging/ILogger.hpp"
#include "statuses/StatusFactory.hpp"
#include "view/IGameView.hpp"
#include "world/VisibilityMap.hpp"
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

template <typename LevelSource>
class Game : public IGame {
public:
	Game(const Difficulty& difficulty, ICommandSource& input, IGameView& view, ILogger& logger)
		: state_(createNewState(difficulty)), input_(input), view_(view), logger_(logger),
		playerTurn_(state_, logger),
		visibility_(state_.field.getWidth(), state_.field.getHeight()),
		viewMode_(VisualizationMode::STANDARD) {
		logger_.log(LogLevel::GAME_INFO, "Начат уровень 1");
		playerTurn_.chooseStartAbility();
	}

	Game(GameState state, ICommandSource& input, IGameView& view, ILogger& logger)
		: state_(checkLoadedState(std::move(state))), input_(input), view_(view),
		logger_(logger), playerTurn_(state_, logger),
		visibility_(state_.field.getWidth(), state_.field.getHeight()),
		viewMode_(VisualizationMode::STANDARD) {}

	Game(const Game&) = delete;
	Game& operator=(const Game&) = delete;

	GameExit run() override {
		GameExit exit = GameExit::MENU;
		bool isRunning = true;
		while (isRunning) {
			render();
			PlayerTurnResult result = handleCommand(input_.readCommand());

			if (result == PlayerTurnResult::SAVE_REQUESTED) {
				exit = GameExit::SAVE;
				isRunning = false;
			}
			else if (result == PlayerTurnResult::LOAD_REQUESTED) {
				exit = GameExit::LOAD;
				isRunning = false;
			}
			else if (result == PlayerTurnResult::MENU_REQUESTED) {
				exit = GameExit::MENU;
				isRunning = false;
			}
			else {
				if (result == PlayerTurnResult::TURN_ENDED) {
					finishRound();
				}
				isRunning = !checkGameEnd(exit);
			}
		}
		return exit;
	}

	const GameState& getState() const override {
		return state_;
	}

	void setMessage(const std::string& message) override {
		playerTurn_.setMessage(message);
	}

private:
	LevelSource levelSource_;
	RobotPresets presets_;
	GameState state_;
	ICommandSource& input_;
	IGameView& view_;
	ILogger& logger_;
	PlayerTurn playerTurn_;
	ComputerTurns computerTurns_;
	StatusFactory statusFactory_;
	VisibilityMap visibility_;
	VisualizationMode viewMode_;

	GameState createNewState(const Difficulty& difficulty) {
		Level level = levelSource_.createLevel(1, difficulty);
		Robot player = presets_.createPlayer();
		int speed = player.getStats().speed;
		if (!level.field.spawnPlayer(level.playerStart, std::move(player))) {
			throw LevelError("на первом уровне нет места для игрока");
		}
		return GameState{LevelSource::getModeName(), 1, difficulty, speed, false,
			std::move(level.field)};
	}

	GameState checkLoadedState(GameState state) {
		if (state.modeName != LevelSource::getModeName()) {
			throw std::invalid_argument("сохранение сделано в другом режиме игры");
		}
		if (!levelSource_.hasLevel(state.levelNumber)) {
			throw std::invalid_argument("в этом режиме нет уровня " +
				std::to_string(state.levelNumber));
		}
		return state;
	}

	Robot& getPlayer() {
		return state_.field.getRobotAt(state_.field.getPlayerPosition());
	}

	PlayerTurnResult handleCommand(GameCommand command) {
		if (command == GameCommand::SWITCH_VIEW) {
			int next = (static_cast<int>(viewMode_) + 1) % kVisualizationModesCount;
			viewMode_ = static_cast<VisualizationMode>(next);
			return PlayerTurnResult::CONTINUE;
		}

		try {
			return playerTurn_.handle(command);
		}
		catch (const std::logic_error& error) {
			std::string text = std::string("действие не выполнено, ошибка: ") + error.what();
			playerTurn_.setMessage(text);
			logger_.log(LogLevel::GAME_ERROR, "Игрок: " + text);
		}
		return PlayerTurnResult::CONTINUE;
	}

	void finishRound() {
		computerTurns_.run(state_.field, logger_);
		if (state_.field.isPlayerDead()) {
			return;
		}

		state_.field.endTurn();
		if (state_.field.isPlayerDead()) {
			return;
		}

		if (state_.difficulty.hasModifier(Modifier::RANDOM_STATUS_EACH_TURN)) {
			std::unique_ptr<IStatus> status = statusFactory_.createRandom();
			std::string name = status->getName();
			getPlayer().addStatus(std::move(status));
			playerTurn_.setMessage("Модификатор сложности: на вас наложен статус «" + name + "».");
			logger_.log(LogLevel::GAME_INFO, "На игрока наложен случайный статус «" + name + "»");
		}
		playerTurn_.startTurn();
	}

	bool checkGameEnd(GameExit& exit) {
		if (state_.field.isPlayerDead()) {
			logger_.log(LogLevel::GAME_INFO, "Игрок погиб на уровне " +
				std::to_string(state_.levelNumber));
			exit = GameExit::DEFEAT;
			return true;
		}
		if (playerTurn_.isWaitingForChoice() || !isLevelComplete()) {
			return false;
		}
		if (!levelSource_.hasLevel(state_.levelNumber + 1)) {
			logger_.log(LogLevel::GAME_INFO, "Все уровни пройдены");
			exit = GameExit::VICTORY;
			return true;
		}
		goToNextLevel();
		return false;
	}

	bool isLevelComplete() const {
		if (!state_.field.getFactoryPositions().empty()) {
			return false;
		}
		for (const Point& position : state_.field.getRobotPositions()) {
			if (state_.field.getRobotAt(position).getStats().team == TypeRobot::HOSTILE) {
				return false;
			}
		}
		return true;
	}

	void goToNextLevel() {
		int next = state_.levelNumber + 1;
		Level level = levelSource_.createLevel(next, state_.difficulty);
		if (!level.field.canPlaceRobotAt(level.playerStart)) {
			throw LevelError("на уровне " + std::to_string(next) + " нет места для игрока");
		}

		Robot player = state_.field.takePlayer();
		bool keepStatuses = state_.difficulty.hasModifier(Modifier::KEEP_STATUSES_BETWEEN_LEVELS);
		player.prepareForNextLevel(keepStatuses);
		level.field.spawnPlayer(level.playerStart, std::move(player));

		state_.field = std::move(level.field);
		state_.levelNumber = next;
		visibility_ = VisibilityMap(state_.field.getWidth(), state_.field.getHeight());
		playerTurn_.startTurn();
		std::string passed = std::to_string(next - 1);
		playerTurn_.setMessage("Уровень " + passed + " пройден! Начинается уровень " +
			std::to_string(next) + ".");
		logger_.log(LogLevel::GAME_INFO, "Уровень " + passed + " пройден, переход на уровень " +
			std::to_string(next));
	}

	void render() {
		Robot& player = getPlayer();
		visibility_.update(state_.field.getPlayerPosition(), player.getStats().visionRadius,
			state_.field);

		GameScreen screen;
		screen.levelNumber = state_.levelNumber;
		screen.levelsText = levelSource_.getLevelsText();
		screen.difficultyName = state_.difficulty.getName();
		screen.modifierNames = state_.difficulty.getModifierNames();
		screen.remainingSpeed = state_.remainingSpeed;
		screen.mode = viewMode_;
		screen.cursor = playerTurn_.getCursor();
		screen.message = playerTurn_.getMessage();
		screen.menu = playerTurn_.getMenu();
		view_.showGame(state_.field, visibility_, screen);
	}
};

#endif
