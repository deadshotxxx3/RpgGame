#include "app/Application.hpp"
#include "input/InputClosedError.hpp"
#include "input/KeyBindings.hpp"
#include "input/KeyBindingsLoader.hpp"
#include "input/KeyboardInput.hpp"
#include "logging/Logger.hpp"
#include "logging/SingleFileOutput.hpp"
#include "logging/SplitFileOutput.hpp"
#include "utils/ConfigError.hpp"
#include "utils/DataPath.hpp"
#include "view/ConsoleView.hpp"
#include "view/DefaultStyle.hpp"
#include "view/FileStyle.hpp"
#include <exception>
#include <iostream>
#include <string>

using GameView = ConsoleView<FileStyle>;
using GameLogger = Logger<SplitFileOutput>;

namespace {
	const std::string kControlsFile = "config/controls.txt";
}

int main() {
	try {
		GameLogger logger;
		GameView view;
		std::string styleWarning = view.getStyleWarning();
		if (!styleWarning.empty()) {
			logger.log(LogLevel::PROGRAM_ERROR, styleWarning);
		}

		KeyBindings bindings;
		std::string controlsWarning;
		try {
			bindings = KeyBindingsLoader().load(dataPath(kControlsFile));
		}
		catch (const ConfigError& error) {
			controlsWarning = "Ошибка в файле управления " + kControlsFile + ": " +
				error.what() + ". Установлено управление по умолчанию.";
			logger.log(LogLevel::PROGRAM_ERROR, controlsWarning);
		}
		view.setControlsHelp(bindings.describe());

		KeyboardInput input(bindings);
		Application application(input, view, logger);
		if (!styleWarning.empty()) {
			application.addMessage(styleWarning);
		}
		if (!controlsWarning.empty()) {
			application.addMessage(controlsWarning);
		}

		try {
			application.run();
		}
		catch (const InputClosedError& error) {
			logger.log(LogLevel::PROGRAM_INFO, "Ввод закрыт, программа завершена");
			std::cout << "\n" << error.what() << "\n";
		}
	}
	catch (const std::exception& error) {
		std::cerr << "Ошибка: " << error.what() << "\n";
		return 1;
	}
	return 0;
}
