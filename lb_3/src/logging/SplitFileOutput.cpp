#include "logging/SplitFileOutput.hpp"
#include "utils/DataPath.hpp"
#include <filesystem>
#include <stdexcept>

namespace {
	const std::string kLogDirectory = "logs";
	const std::string kInfoFile = "logs/info.log";
	const std::string kErrorFile = "logs/errors.log";
}

SplitFileOutput::SplitFileOutput() {
	std::filesystem::create_directories(dataPath(kLogDirectory));
	infoFile_.open(dataPath(kInfoFile), std::ios::app);
	errorFile_.open(dataPath(kErrorFile), std::ios::app);
	if (!infoFile_ || !errorFile_) {
		throw std::runtime_error("не удалось открыть файлы логов в папке " + kLogDirectory);
	}
}

void SplitFileOutput::write(LogLevel level, const std::string& line) {
	if (isErrorLevel(level)) {
		errorFile_ << line << std::endl;
	}
	else {
		infoFile_ << line << std::endl;
	}
}
