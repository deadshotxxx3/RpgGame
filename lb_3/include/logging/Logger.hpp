#ifndef ROBOT_GAME_LOGGING_LOGGER_HPP_
#define ROBOT_GAME_LOGGING_LOGGER_HPP_

#include "logging/ILogger.hpp"
#include "logging/LogLevel.hpp"

template <typename Output>
class Logger : public ILogger {
public:
	Logger() {
		for (int i = 0; i < kLogLevelsCount; ++i) {
			enabled_[i] = true;
		}
	}

	void log(LogLevel level, const std::string& message) override {
		if (isEnabled(level)) {
			output_.write(level, formatLogLine(level, message));
		}
	}

	void setEnabled(LogLevel level, bool enabled) override {
		enabled_[static_cast<int>(level)] = enabled;
	}

	bool isEnabled(LogLevel level) const override {
		return enabled_[static_cast<int>(level)];
	}

private:
	Output output_;
	bool enabled_[kLogLevelsCount];
};

#endif
