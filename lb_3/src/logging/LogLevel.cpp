#include "logging/LogLevel.hpp"
#include <ctime>
#include <iomanip>
#include <sstream>

std::string getLogLevelName(LogLevel level) {
	switch (level) {
		case LogLevel::PROGRAM_INFO:
			return "Информация о программе";
		case LogLevel::GAME_INFO:
			return "Информация об игре";
		case LogLevel::PROGRAM_ERROR:
			return "Ошибки программы";
		case LogLevel::GAME_ERROR:
			return "Ошибки в игре";
	}
	return "Неизвестный уровень";
}

bool isErrorLevel(LogLevel level) {
	return level == LogLevel::PROGRAM_ERROR || level == LogLevel::GAME_ERROR;
}

std::string formatLogLine(LogLevel level, const std::string& message) {
	std::time_t now = std::time(nullptr);
	std::ostringstream line;
	line << "[" << std::put_time(std::localtime(&now), "%Y-%m-%d %H:%M:%S") << "] ["
		<< getLogLevelName(level) << "] " << message;
	return line.str();
}
