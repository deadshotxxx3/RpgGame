#ifndef ROBOT_GAME_LOGGING_SINGLE_FILE_OUTPUT_HPP_
#define ROBOT_GAME_LOGGING_SINGLE_FILE_OUTPUT_HPP_

#include "logging/LogLevel.hpp"
#include <fstream>
#include <string>

class SingleFileOutput {
public:
	SingleFileOutput();

	void write(LogLevel level, const std::string& line);

private:
	std::ofstream file_;
};

#endif
