#ifndef ROBOT_GAME_INPUT_INPUT_CLOSED_ERROR_HPP_
#define ROBOT_GAME_INPUT_INPUT_CLOSED_ERROR_HPP_

#include <stdexcept>

class InputClosedError : public std::runtime_error {
public:
	InputClosedError() : std::runtime_error("ввод закрыт, программа завершена") {}
};

#endif
