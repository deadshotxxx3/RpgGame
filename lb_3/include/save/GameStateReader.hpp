#ifndef ROBOT_GAME_SAVE_GAME_STATE_READER_HPP_
#define ROBOT_GAME_SAVE_GAME_STATE_READER_HPP_

#include "abilities/AbilityFactory.hpp"
#include "game/GameState.hpp"
#include "items/ItemFactory.hpp"
#include "statuses/StatusFactory.hpp"
#include <istream>
#include <string>
#include <vector>

class GameStateReader {
public:
	GameState read(const std::string& text) const;

private:
	AbilityFactory abilityFactory_;
	StatusFactory statusFactory_;
	ItemFactory itemFactory_;

	Difficulty readDifficulty(std::istream& in) const;
	Field readField(std::istream& in) const;
	Cell readCell(const std::string& token) const;
	void readFactories(std::istream& in, Field& field) const;
	void readRobots(std::istream& in, Field& field) const;
	Robot readRobot(std::istream& in) const;
	RobotStats readBaseStats(std::istream& in) const;
	std::vector<int> readParameters(std::istream& in) const;
};

#endif
