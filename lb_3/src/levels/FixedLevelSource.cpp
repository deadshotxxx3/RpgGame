#include "levels/FixedLevelSource.hpp"
#include "levels/LevelError.hpp"
#include "utils/DataPath.hpp"
#include <filesystem>

namespace {
	const std::string kLevelsDirectory = "levels/";
}

FixedLevelSource::FixedLevelSource() : levelsCount_(0) {
	bool found = std::filesystem::exists(getLevelPath(1));
	while (found) {
		++levelsCount_;
		found = std::filesystem::exists(getLevelPath(levelsCount_ + 1));
	}
}

bool FixedLevelSource::hasLevel(int number) const {
	return number >= 1 && number <= levelsCount_;
}

std::string FixedLevelSource::getLevelsText() const {
	return "из " + std::to_string(levelsCount_);
}

Level FixedLevelSource::createLevel(int number, const Difficulty& difficulty) {
	if (!hasLevel(number)) {
		throw LevelError("нет файла для уровня " + std::to_string(number) + ": " +
			getLevelPath(number));
	}
	return reader_.read(getLevelPath(number), difficulty);
}

std::string FixedLevelSource::getLevelPath(int number) {
	return dataPath(kLevelsDirectory + "level" + std::to_string(number) + ".txt");
}
