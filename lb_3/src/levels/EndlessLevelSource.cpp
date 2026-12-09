#include "levels/EndlessLevelSource.hpp"

Level EndlessLevelSource::createLevel(int number, const Difficulty& difficulty) {
	return builder_.build(number, difficulty);
}
