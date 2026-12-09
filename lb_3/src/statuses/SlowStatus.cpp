#include "statuses/SlowStatus.hpp"
#include <stdexcept>

SlowStatus::SlowStatus(int turns) : turns_(turns) {
	if (turns <= 0) {
		throw std::invalid_argument("SlowStatus: число ходов должно быть > 0");
	}
}
