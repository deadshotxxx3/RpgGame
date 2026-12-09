#include "logging/SingleFileOutput.hpp"
#include "utils/DataPath.hpp"
#include <filesystem>
#include <stdexcept>

namespace {
	const std::string kLogDirectory = "logs";
	const std::string kLogFile = "logs/game.log";
}

SingleFileOutput::SingleFileOutput() {
	std::filesystem::create_directories(dataPath(kLogDirectory));
	file_.open(dataPath(kLogFile), std::ios::app);
	if (!file_) {
		throw std::runtime_error("не удалось открыть файл лога " + kLogFile);
	}
}

void SingleFileOutput::write(LogLevel, const std::string& line) {
	file_ << line << std::endl;
}
