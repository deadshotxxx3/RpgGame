#ifndef ROBOT_GAME_SAVE_SAVE_ERROR_HPP_
#define ROBOT_GAME_SAVE_SAVE_ERROR_HPP_

#include <stdexcept>
#include <string>

class SaveError : public std::runtime_error {
public:
	explicit SaveError(const std::string& message) : std::runtime_error(message) {}
};

#endif
