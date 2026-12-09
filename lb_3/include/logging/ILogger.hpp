#ifndef ROBOT_GAME_LOGGING_I_LOGGER_HPP_
#define ROBOT_GAME_LOGGING_I_LOGGER_HPP_

#include "logging/LogLevel.hpp"
#include <string>

class ILogger {
public:
	virtual ~ILogger() = default;

	virtual void log(LogLevel level, const std::string& message) = 0;
	virtual void setEnabled(LogLevel level, bool enabled) = 0;
	virtual bool isEnabled(LogLevel level) const = 0;
};

#endif
