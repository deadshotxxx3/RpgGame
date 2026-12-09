#ifndef ROBOT_GAME_GAME_COMPUTER_TURNS_HPP_
#define ROBOT_GAME_GAME_COMPUTER_TURNS_HPP_

#include "entities/RobotAI.hpp"
#include "logging/ILogger.hpp"
#include "world/Field.hpp"
#include <string>

class ComputerTurns {
public:
	void run(Field& field, ILogger& logger);

private:
	RobotAI ai_;

	Point moveRobot(Field& field, Point position, ILogger& logger);
	std::string getRobotName(const Field& field, Point position) const;
	std::string describeTarget(const Field& field, Point from, Point target) const;
};

#endif
