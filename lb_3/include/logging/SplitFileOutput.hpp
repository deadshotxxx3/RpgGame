#ifndef ROBOT_GAME_LOGGING_SPLIT_FILE_OUTPUT_HPP_
#define ROBOT_GAME_LOGGING_SPLIT_FILE_OUTPUT_HPP_

#include "logging/LogLevel.hpp"
#include <fstream>
#include <string>

class SplitFileOutput {
public:
	SplitFileOutput();

	void write(LogLevel level, const std::string& line);

private:
	std::ofstream infoFile_;
	std::ofstream errorFile_;
};

#endif
