#ifndef ROBOT_GAME_UTILS_CONFIG_ERROR_HPP_
#define ROBOT_GAME_UTILS_CONFIG_ERROR_HPP_

#include <stdexcept>
#include <string>

class ConfigError : public std::runtime_error {
public:
	explicit ConfigError(const std::string& message) : std::runtime_error(message) {}
};

#endif
