#include "world/StatusLetters.hpp"
#include <stdexcept>

namespace {
	struct StatusLetter {
		StatusType type;
		char letter;
	};

	const StatusLetter kStatusLetters[] = {
		{StatusType::SLOW, 'S'},
		{StatusType::OVERLOAD, 'O'},
		{StatusType::BURNING, 'B'},
		{StatusType::SHIELD, 'H'},
		{StatusType::ITEM_PICKUP, 'I'}
	};
}

char statusToLetter(StatusType type) {
	for (const StatusLetter& item : kStatusLetters) {
		if (item.type == type) {
			return item.letter;
		}
	}
	throw std::invalid_argument("statusToLetter: этот статус не бывает на клетках");
}

bool letterToStatus(char letter, StatusType& type) {
	for (const StatusLetter& item : kStatusLetters) {
		if (item.letter == letter) {
			type = item.type;
			return true;
		}
	}
	return false;
}
