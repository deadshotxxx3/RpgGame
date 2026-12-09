#include "entities/RobotFactory.hpp"
#include <algorithm>
#include <stdexcept>

RobotFactory::RobotFactory(int maxHp, int spawnInterval, const RobotStats& enemyStats,
		int enemyRank)
	: currentHp_(maxHp), maxHp_(maxHp),
	spawnInterval_(spawnInterval), counter_(0),
	enemyStats_(enemyStats), enemyRank_(enemyRank) {
	if (maxHp <= 0) {
		throw std::invalid_argument("RobotFactory: здоровье завода должно быть > 0");
	}
	if (spawnInterval <= 0) {
		throw std::invalid_argument("RobotFactory: интервал создания должен быть > 0");
	}
	if (enemyStats.team != TypeRobot::HOSTILE) {
		throw std::invalid_argument("RobotFactory: завод создаёт только вражеских роботов");
	}
	if (enemyRank < 1) {
		throw std::invalid_argument("RobotFactory: ранг врагов должен быть >= 1");
	}
}

void RobotFactory::takeDamage(int damage) {
	if (damage < 0) {
		throw std::invalid_argument("RobotFactory: урон должен быть >= 0");
	}
	currentHp_ = std::max(0, currentHp_ - damage);
}

bool RobotFactory::tick() {
	++counter_;
	if (counter_ < spawnInterval_) {
		return false;
	}
	counter_ = 0;
	return true;
}

Robot RobotFactory::createEnemy() {
	Robot enemy(enemyStats_);
	enemy.addAbility(abilityFactory_.createEnemyAbility());
	enemy.promoteTo(enemyRank_);
	return enemy;
}

void RobotFactory::restoreState(int hp, int counter) {
	if (hp <= 0 || hp > maxHp_ || counter < 0 || counter >= spawnInterval_) {
		throw std::invalid_argument("RobotFactory: некорректное состояние завода");
	}
	currentHp_ = hp;
	counter_ = counter;
}
