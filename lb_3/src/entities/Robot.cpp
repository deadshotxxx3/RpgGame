#include "entities/Robot.hpp"
#include <algorithm>
#include <stdexcept>

namespace {
	constexpr int kHpGrowthPerRank = 3;
	constexpr int kDamageGrowthPerRank = 1;
	constexpr int kEnergyGrowthPerRank = 2;
	constexpr int kSpeedGrowthPerRank = 1;
	constexpr double kExpMultiplier = 1.5;
	constexpr int kEnergyRegenPerTurn = 2;
}

Robot::Robot(const RobotStats& stats) : stats_(stats) {
	if (stats.maxHp <= 0 || stats.damage <= 0 || stats.heal <= 0 || stats.maxEnergy <= 0 ||
			stats.needExp <= 0 || stats.speed <= 0 || stats.visionRadius <= 0) {
		throw std::invalid_argument("Robot: все характеристики должны быть > 0");
	}

	stats_.hp = stats_.maxHp;
	stats_.energy = stats_.maxEnergy;
	stats_.currentExp = 0;
	stats_.rank = 1;
}

int Robot::getDamage() const {
	int damage = stats_.damage;
	for (const auto& status : statuses_) {
		damage += status->getDamageBonus();
	}
	return damage;
}

bool Robot::canMove() const {
	for (const auto& status : statuses_) {
		if (status->blocksMovement()) {
			return false;
		}
	}
	return true;
}

void Robot::changeHp(int change) {
	stats_.hp = std::clamp(stats_.hp + change, 0, stats_.maxHp);
}

void Robot::takeDamage(int damage) {
	if (damage < 0) {
		throw std::invalid_argument("Robot: урон должен быть >= 0");
	}
	for (auto& status : statuses_) {
		damage = status->absorbDamage(damage);
	}
	removeExpiredStatuses();
	changeHp(-damage);
}

void Robot::restoreEnergy(int amount) {
	if (amount < 0) {
		throw std::invalid_argument("Robot: количество энергии должно быть >= 0");
	}
	stats_.energy = std::min(stats_.energy + amount, stats_.maxEnergy);
}

void Robot::interact(Robot& other) {
	if (stats_.team != other.stats_.team) {
		other.takeDamage(getDamage());
	}
	else {
		other.changeHp(stats_.heal);
	}
}

void Robot::addExp(int amount) {
	stats_.currentExp += amount;
	while (stats_.currentExp >= stats_.needExp) {
		stats_.currentExp -= stats_.needExp;
		rankUp();
	}
}

void Robot::promoteTo(int rank) {
	while (stats_.rank < rank) {
		rankUp();
	}
}

void Robot::rankUp() {
	++stats_.rank;
	stats_.maxHp += kHpGrowthPerRank;
	stats_.damage += kDamageGrowthPerRank;
	stats_.maxEnergy += kEnergyGrowthPerRank;
	stats_.speed += kSpeedGrowthPerRank;
	stats_.needExp = static_cast<int>(stats_.needExp * kExpMultiplier);
	stats_.hp = stats_.maxHp;
	stats_.energy = stats_.maxEnergy;
}

void Robot::endTurn() {
	restoreEnergy(kEnergyRegenPerTurn);
	for (auto& status : statuses_) {
		status->onTurnEnd(*this);
	}
	removeExpiredStatuses();
}

void Robot::prepareForNextLevel(bool keepStatuses) {
	stats_.energy = stats_.maxEnergy;
	if (!keepStatuses) {
		statuses_.clear();
	}
}

void Robot::restoreStats(const RobotStats& stats) {
	bool baseIsValid = stats.maxHp > 0 && stats.damage > 0 && stats.heal > 0 &&
		stats.maxEnergy > 0 && stats.needExp > 0 && stats.speed > 0 && stats.visionRadius > 0;
	bool hpIsValid = stats.hp > 0 && stats.hp <= stats.maxHp;
	bool energyIsValid = stats.energy >= 0 && stats.energy <= stats.maxEnergy;
	bool expIsValid = stats.currentExp >= 0 && stats.currentExp < stats.needExp;
	if (!baseIsValid || !hpIsValid || !energyIsValid || !expIsValid || stats.rank < 1) {
		throw std::invalid_argument("Robot: некорректные характеристики робота");
	}
	stats_ = stats;
}

void Robot::addAbility(std::unique_ptr<IAbility> ability) {
	if (!ability) {
		throw std::invalid_argument("Robot: способность не должна быть пустой");
	}
	if (hasAbility(ability->getType())) {
		throw std::invalid_argument("Robot: у робота уже есть эта способность");
	}
	abilities_.push_back(std::move(ability));
}

bool Robot::hasAbility(AbilityType type) const {
	for (const auto& ability : abilities_) {
		if (ability->getType() == type) {
			return true;
		}
	}
	return false;
}

AbilityResult Robot::useAbility(int index, Field& field, Point self, Point target) {
	IAbility& ability = *abilities_.at(index);

	if (isOverloaded()) {
		removeOverload();
		return AbilityResult::OVERLOADED;
	}
	if (stats_.energy < ability.getEnergyCost()) {
		return AbilityResult::NOT_ENOUGH_ENERGY;
	}
	if (!ability.use(field, self, target)) {
		return AbilityResult::INVALID_TARGET;
	}

	stats_.energy -= ability.getEnergyCost();
	return AbilityResult::USED;
}

void Robot::addStatus(std::unique_ptr<IStatus> status) {
	if (!status) {
		throw std::invalid_argument("Robot: статус не должен быть пустым");
	}

	status->onApply(*this);
	if (status->isExpired()) {
		return;
	}

	for (auto& existing : statuses_) {
		if (existing->getType() == status->getType()) {
			existing->stack(*status);
			return;
		}
	}
	statuses_.push_back(std::move(status));
}

void Robot::enableInventory() {
	if (!inventory_) {
		inventory_ = std::make_unique<Inventory>();
	}
}

Inventory& Robot::getInventory() {
	if (!inventory_) {
		throw std::logic_error("Robot: у этого робота нет инвентаря");
	}
	return *inventory_;
}

const Inventory& Robot::getInventory() const {
	if (!inventory_) {
		throw std::logic_error("Robot: у этого робота нет инвентаря");
	}
	return *inventory_;
}

bool Robot::isOverloaded() const {
	for (const auto& status : statuses_) {
		if (status->blocksAbility()) {
			return true;
		}
	}
	return false;
}

void Robot::removeOverload() {
	for (auto it = statuses_.begin(); it != statuses_.end();) {
		if ((*it)->blocksAbility()) {
			it = statuses_.erase(it);
		}
		else {
			++it;
		}
	}
}

void Robot::removeExpiredStatuses() {
	for (auto it = statuses_.begin(); it != statuses_.end();) {
		if ((*it)->isExpired()) {
			it = statuses_.erase(it);
		}
		else {
			++it;
		}
	}
}
