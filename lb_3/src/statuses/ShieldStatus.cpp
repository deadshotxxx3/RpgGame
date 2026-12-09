#include "statuses/ShieldStatus.hpp"
#include <stdexcept>

ShieldStatus::ShieldStatus(int amount) : amount_(amount) {
	if (amount <= 0) {
		throw std::invalid_argument("ShieldStatus: размер щита должен быть > 0");
	}
}

int ShieldStatus::absorbDamage(int damage) {
	if (damage < amount_) {
		amount_ -= damage;
		return 0;
	}

	int damageLeft = damage - amount_;
	amount_ = 0;
	return damageLeft;
}
