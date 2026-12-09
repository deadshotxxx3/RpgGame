#include "app/Application.hpp"
#include "game/Game.hpp"
#include "input/InputClosedError.hpp"
#include "levels/EndlessLevelSource.hpp"
#include "levels/FixedLevelSource.hpp"
#include "levels/RandomLevelSource.hpp"
#include "save/SaveError.hpp"
#include <vector>

namespace {
	constexpr int kCancelled = -1;
	constexpr int kRandomLevelsCount = 3;

	using RandomLevels = RandomLevelSource<kRandomLevelsCount>;

	constexpr int kFixedMode = 0;
	constexpr int kRandomMode = 1;
	constexpr int kEndlessMode = 2;

	std::string getModeTitle(const std::string& modeName) {
		if (modeName == FixedLevelSource::getModeName()) {
			return "фиксированные уровни";
		}
		if (modeName == RandomLevels::getModeName()) {
			return "случайные уровни";
		}
		if (modeName == EndlessLevelSource::getModeName()) {
			return "бесконечный режим";
		}
		return "неизвестный режим";
	}
}

Application::Application(ICommandSource& input, IGameView& view, ILogger& logger)
	: input_(input), view_(view), logger_(logger) {}

void Application::addMessage(const std::string& message) {
	if (!message_.empty()) {
		message_ += "\n";
	}
	message_ += message;
}

void Application::run() {
	logger_.log(LogLevel::PROGRAM_INFO, "Программа запущена");
	bool isRunning = true;
	while (isRunning) {
		MainMenuItem item = chooseMainMenuItem();
		if (item == MainMenuItem::CONTINUE) {
			logger_.log(LogLevel::PROGRAM_INFO, "Продолжение текущей игры");
			playCurrentGame();
		}
		else if (item == MainMenuItem::NEW_GAME) {
			startNewGame();
		}
		else if (item == MainMenuItem::LOAD_GAME) {
			if (loadGame() == LoadResult::LOADED) {
				playCurrentGame();
			}
		}
		else if (item == MainMenuItem::LOG_SETTINGS) {
			changeLogSettings();
		}
		else {
			isRunning = false;
		}
	}
	logger_.log(LogLevel::PROGRAM_INFO, "Выход из программы");
}

int Application::runMenu(const Menu& menu, const std::string& message) {
	Menu currentMenu = menu;
	int choice = kCancelled;
	bool isChoosing = true;
	while (isChoosing) {
		view_.showMenu(currentMenu, message);
		MenuAction action = currentMenu.handle(input_.readCommand());
		if (action == MenuAction::CHOSEN) {
			choice = currentMenu.getSelected();
			isChoosing = false;
		}
		else if (action == MenuAction::CANCELLED) {
			isChoosing = false;
		}
	}
	return choice;
}

Application::MainMenuItem Application::chooseMainMenuItem() {
	std::vector<MainMenuItem> items;
	std::vector<std::string> options;
	if (currentGame_) {
		items.push_back(MainMenuItem::CONTINUE);
		options.push_back("Продолжить игру");
	}
	items.push_back(MainMenuItem::NEW_GAME);
	options.push_back("Новая игра");
	items.push_back(MainMenuItem::LOAD_GAME);
	options.push_back("Загрузить игру");
	items.push_back(MainMenuItem::LOG_SETTINGS);
	options.push_back("Настройки логирования");
	items.push_back(MainMenuItem::EXIT);
	options.push_back("Выход");

	int choice = runMenu(Menu("Главное меню:", options, false), message_);
	message_.clear();
	return items[choice];
}

void Application::startNewGame() {
	std::vector<std::string> modes = {
		"Фиксированные уровни (из файлов levels/)",
		"Случайные уровни (" + std::to_string(kRandomLevelsCount) + " уровня)",
		"Бесконечный режим"
	};
	int mode = runMenu(Menu("Выберите режим игры:", modes, true), "");
	if (mode == kCancelled) {
		return;
	}

	std::vector<std::string> levels = {
		"Лёгкая: обычные враги, без модификаторов",
		"Средняя: враги на 1 ранг сильнее, 1 случайный модификатор",
		"Сложная: враги на 2 ранга сильнее, 2 случайных модификатора"
	};
	int level = runMenu(Menu("Выберите сложность:", levels, true), "");
	if (level == kCancelled) {
		return;
	}

	Difficulty difficulty = Difficulty::createWithRandomModifiers(
		static_cast<DifficultyLevel>(level), random_);
	try {
		std::unique_ptr<IGame> game = createNewGame(mode, difficulty);
		currentGame_ = std::move(game);
	}
	catch (const std::exception& error) {
		message_ = std::string("Не удалось начать игру: ") + error.what();
		logger_.log(LogLevel::PROGRAM_ERROR, message_);
		return;
	}

	std::string modifiers = "нет";
	if (!difficulty.getModifiers().empty()) {
		modifiers.clear();
		for (const std::string& name : difficulty.getModifierNames()) {
			modifiers += "[" + name + "]";
		}
	}
	logger_.log(LogLevel::PROGRAM_INFO, "Начата новая игра: " +
		getModeTitle(currentGame_->getState().modeName) + ", сложность " + difficulty.getName() +
		", модификаторы: " + modifiers);
	playCurrentGame();
}

std::unique_ptr<IGame> Application::createNewGame(int mode, const Difficulty& difficulty) {
	if (mode == kFixedMode) {
		return std::make_unique<Game<FixedLevelSource>>(difficulty, input_, view_, logger_);
	}
	if (mode == kRandomMode) {
		return std::make_unique<Game<RandomLevels>>(difficulty, input_, view_, logger_);
	}
	if (mode == kEndlessMode) {
		return std::make_unique<Game<EndlessLevelSource>>(difficulty, input_, view_, logger_);
	}
	throw std::invalid_argument("неизвестный режим игры");
}

std::unique_ptr<IGame> Application::createLoadedGame(GameState state) {
	if (state.modeName == FixedLevelSource::getModeName()) {
		return std::make_unique<Game<FixedLevelSource>>(std::move(state), input_, view_,
			logger_);
	}
	if (state.modeName == RandomLevels::getModeName()) {
		return std::make_unique<Game<RandomLevels>>(std::move(state), input_, view_, logger_);
	}
	if (state.modeName == EndlessLevelSource::getModeName()) {
		return std::make_unique<Game<EndlessLevelSource>>(std::move(state), input_, view_,
			logger_);
	}
	throw SaveError("неизвестный режим игры \"" + state.modeName + "\"");
}

void Application::playCurrentGame() {
	bool isPlaying = true;
	while (isPlaying) {
		GameExit exit = GameExit::MENU;
		bool hasError = false;
		try {
			exit = currentGame_->run();
		}
		catch (const InputClosedError&) {
			throw;
		}
		catch (const std::exception& error) {
			message_ = std::string("Игра прервана из-за ошибки: ") + error.what();
			logger_.log(LogLevel::PROGRAM_ERROR, message_);
			hasError = true;
		}

		if (hasError) {
			currentGame_.reset();
			isPlaying = false;
		}
		else if (exit == GameExit::SAVE) {
			saveCurrentGame();
		}
		else if (exit == GameExit::LOAD) {
			if (loadGame() == LoadResult::FAILED) {
				currentGame_->setMessage(message_);
			}
			message_.clear();
		}
		else if (exit == GameExit::MENU) {
			logger_.log(LogLevel::PROGRAM_INFO, "Выход в главное меню");
			isPlaying = false;
		}
		else {
			showGameResult(exit);
			currentGame_.reset();
			isPlaying = false;
		}
	}
}

void Application::saveCurrentGame() {
	int slot = chooseSlot("Сохранить игру в слот:");
	if (slot == kCancelled) {
		currentGame_->setMessage("Сохранение отменено.");
		return;
	}

	try {
		saveSystem_.save(currentGame_->getState(), slot);
		currentGame_->setMessage("Игра сохранена в слот " + std::to_string(slot) + ".");
		logger_.log(LogLevel::PROGRAM_INFO, "Игра сохранена в слот " + std::to_string(slot));
	}
	catch (const SaveError& error) {
		std::string text = std::string("Не удалось сохранить игру: ") + error.what();
		currentGame_->setMessage(text);
		logger_.log(LogLevel::PROGRAM_ERROR, text);
	}
}

Application::LoadResult Application::loadGame() {
	int slot = chooseSlot("Загрузить игру из слота:");
	if (slot == kCancelled) {
		return LoadResult::CANCELLED;
	}

	std::string slotText = "слот " + std::to_string(slot);
	logger_.log(LogLevel::PROGRAM_INFO, "Попытка загрузки, " + slotText);
	try {
		std::unique_ptr<IGame> game = createLoadedGame(saveSystem_.load(slot));
		currentGame_ = std::move(game);
	}
	catch (const std::exception& error) {
		message_ = "Не удалось загрузить " + slotText + ": " + error.what() +
			". Состояние не изменилось.";
		logger_.log(LogLevel::PROGRAM_ERROR, message_);
		return LoadResult::FAILED;
	}

	currentGame_->setMessage("Игра загружена: " + slotText + ".");
	logger_.log(LogLevel::PROGRAM_INFO, "Игра загружена, " + slotText);
	return LoadResult::LOADED;
}

int Application::chooseSlot(const std::string& title) {
	std::vector<std::string> options;
	for (int slot = 1; slot <= SaveSystem::kSlotsCount; ++slot) {
		SlotInfo info = saveSystem_.getSlotInfo(slot);
		std::string text = "Слот " + std::to_string(slot) + ": ";
		if (!info.exists) {
			text += "пусто";
		}
		else if (!info.isReadable) {
			text += "повреждённый файл";
		}
		else {
			text += getModeTitle(info.modeName) + ", уровень " + std::to_string(info.levelNumber);
		}
		options.push_back(text);
	}

	int choice = runMenu(Menu(title, options, true), "");
	if (choice == kCancelled) {
		return kCancelled;
	}
	return choice + 1;
}

void Application::showGameResult(GameExit exit) {
	std::string level = std::to_string(currentGame_->getState().levelNumber);
	std::string title = "ПОРАЖЕНИЕ. Робот игрока уничтожен на уровне " + level + ".";
	if (exit == GameExit::VICTORY) {
		title = "ПОБЕДА! Все уровни пройдены.";
	}
	logger_.log(LogLevel::PROGRAM_INFO, "Игра окончена: " + title);
	runMenu(Menu(title, {"В главное меню"}, false), "");
}

void Application::changeLogSettings() {
	int selected = 0;
	bool isDone = false;
	while (!isDone) {
		std::vector<std::string> options;
		for (int i = 0; i < kLogLevelsCount; ++i) {
			LogLevel level = static_cast<LogLevel>(i);
			std::string mark = logger_.isEnabled(level) ? "[x] " : "[ ] ";
			options.push_back(mark + getLogLevelName(level));
		}
		options.push_back("Готово");

		Menu menu("Что записывать в лог (подтверждение включает или выключает):", options, true,
			selected);
		int choice = runMenu(menu, "");
		if (choice == kCancelled || choice == kLogLevelsCount) {
			isDone = true;
		}
		else {
			LogLevel level = static_cast<LogLevel>(choice);
			bool isEnabled = !logger_.isEnabled(level);
			logger_.setEnabled(level, isEnabled);
			logger_.log(LogLevel::PROGRAM_INFO, "Логирование \"" + getLogLevelName(level) +
				"\" " + (isEnabled ? "включено" : "выключено"));
			selected = choice;
		}
	}
}
