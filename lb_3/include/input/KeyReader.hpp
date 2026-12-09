#ifndef ROBOT_GAME_INPUT_KEY_READER_HPP_
#define ROBOT_GAME_INPUT_KEY_READER_HPP_

#include <termios.h>

class KeyReader {
public:
	KeyReader();
	~KeyReader();

	KeyReader(const KeyReader&) = delete;
	KeyReader& operator=(const KeyReader&) = delete;

	char readKey();

private:
	bool isTerminal_;
	termios oldSettings_;
};

#endif
