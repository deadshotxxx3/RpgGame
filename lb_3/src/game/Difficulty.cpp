#include "game/Difficulty.hpp"
#include <algorithm>
#include <stdexcept>

namespace {
	const std::vector<Modifier> kAllModifiers = {
		Modifier::ONE_ABILITY_PER_TURN,
		Modifier::RANDOM_STATUS_EACH_TURN,
		Modifier::KEEP_STATUSES_BETWEEN_LEVELS,
		Modifier::NO_ABILITY_UPGRADES
	};
}

Difficulty::Difficulty(DifficultyLevel level, const std::vector<Modifier>& modifiers)
	: level_(level), modifiers_(modifiers) {
	for (size_t i = 0; i < modifiers_.size(); ++i) {
		for (size_t j = i + 1; j < modifiers_.size(); ++j) {
			if (modifiers_[i] == modifiers_[j]) {
				throw std::invalid_argument("Difficulty: модификатор повторяется");
			}
		}
	}
}

Difficulty Difficulty::createWithRandomModifiers(DifficultyLevel level, RandomGenerator& random) {
	int count = static_cast<int>(level);
	std::vector<Modifier> available = kAllModifiers;
	std::vector<Modifier> chosen;
	for (int i = 0; i < count; ++i) {
		int index = random.nextInt(0, static_cast<int>(available.size()) - 1);
		chosen.push_back(available[index]);
		available.erase(available.begin() + index);
	}
	return Difficulty(level, chosen);
}

std::string Difficulty::getLevelName(DifficultyLevel level) {
	if (level == DifficultyLevel::EASY) {
		return "лёгкая";
	}
	if (level == DifficultyLevel::NORMAL) {
		return "средняя";
	}
	return "сложная";
}

std::string Difficulty::getModifierName(Modifier modifier) {
	switch (modifier) {
		case Modifier::ONE_ABILITY_PER_TURN:
			return "только одна способность за ход";
		case Modifier::RANDOM_STATUS_EACH_TURN:
			return "каждый ход на игрока накладывается случайный статус";
		case Modifier::KEEP_STATUSES_BETWEEN_LEVELS:
			return "статусы не снимаются при переходе на новый уровень";
		case Modifier::NO_ABILITY_UPGRADES:
			return "нельзя улучшать способности при повышении ранга";
	}
	return "неизвестный модификатор";
}

bool Difficulty::hasModifier(Modifier modifier) const {
	return std::find(modifiers_.begin(), modifiers_.end(), modifier) != modifiers_.end();
}

int Difficulty::getEnemyRankBonus() const {
	return static_cast<int>(level_);
}

std::string Difficulty::getName() const {
	return getLevelName(level_);
}

std::vector<std::string> Difficulty::getModifierNames() const {
	std::vector<std::string> names;
	for (Modifier modifier : modifiers_) {
		names.push_back(getModifierName(modifier));
	}
	return names;
}
