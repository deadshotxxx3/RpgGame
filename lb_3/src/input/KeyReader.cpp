#include "input/KeyReader.hpp"
#include "input/InputClosedError.hpp"
#include <cctype>
#include <iostream>
#include <unistd.h>

namespace {
	constexpr char kCtrlC = 3;
	constexpr char kCtrlD = 4;
}

KeyReader::KeyReader() : isTerminal_(isatty(STDIN_FILENO) == 1), oldSettings_() {
	if (isTerminal_) {
		tcgetattr(STDIN_FILENO, &oldSettings_);
		termios newSettings = oldSettings_;
		newSettings.c_lflag &= ~(ICANON | ECHO | ISIG);
		newSettings.c_cc[VMIN] = 1;
		newSettings.c_cc[VTIME] = 0;
		tcsetattr(STDIN_FILENO, TCSANOW, &newSettings);
	}
}

KeyReader::~KeyReader() {
	if (isTerminal_) {
		tcsetattr(STDIN_FILENO, TCSANOW, &oldSettings_);
	}
}

char KeyReader::readKey() {
	char key = 0;
	bool hasKey = false;
	while (!hasKey) {
		if (!std::cin.get(key) || key == kCtrlC || key == kCtrlD) {
			throw InputClosedError();
		}
		hasKey = key != '\n' && key != '\r';
	}
	return static_cast<char>(std::tolower(static_cast<unsigned char>(key)));
}
