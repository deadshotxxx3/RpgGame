#include "statuses/AttackBoostStatus.hpp"
#include <stdexcept>

AttackBoostStatus::AttackBoostStatus(int bonus, int turns) : bonus_(bonus), turns_(turns) {
	if (bonus <= 0 || turns <= 0) {
		throw std::invalid_argument("AttackBoostStatus: бонус и число ходов должны быть > 0");
	}
}
