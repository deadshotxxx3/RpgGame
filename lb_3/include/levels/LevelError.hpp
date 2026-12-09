#ifndef ROBOT_GAME_LEVELS_LEVEL_ERROR_HPP_
#define ROBOT_GAME_LEVELS_LEVEL_ERROR_HPP_

#include <stdexcept>
#include <string>

class LevelError : public std::runtime_error {
public:
	explicit LevelError(const std::string& message) : std::runtime_error(message) {}
};

#endif
