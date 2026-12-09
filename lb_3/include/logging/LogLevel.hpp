#ifndef ROBOT_GAME_LOGGING_LOG_LEVEL_HPP_
#define ROBOT_GAME_LOGGING_LOG_LEVEL_HPP_

#include <string>

enum class LogLevel {
	PROGRAM_INFO,
	GAME_INFO,
	PROGRAM_ERROR,
	GAME_ERROR
};

constexpr int kLogLevelsCount = 4;

std::string getLogLevelName(LogLevel level);
bool isErrorLevel(LogLevel level);
std::string formatLogLine(LogLevel level, const std::string& message);

#endif
