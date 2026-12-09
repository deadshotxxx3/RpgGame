#ifndef ROBOT_GAME_SAVE_GAME_STATE_WRITER_HPP_
#define ROBOT_GAME_SAVE_GAME_STATE_WRITER_HPP_

#include "game/GameState.hpp"
#include <ostream>
#include <string>
#include <vector>

class GameStateWriter {
public:
	std::string write(const GameState& state) const;

private:
	void writeCells(std::ostream& out, const Field& field) const;
	void writeFactories(std::ostream& out, const Field& field) const;
	void writeRobots(std::ostream& out, const Field& field) const;
	void writeRobot(std::ostream& out, const Robot& robot) const;
	void writeBaseStats(std::ostream& out, const RobotStats& stats) const;
	void writeParameters(std::ostream& out, int type, const std::vector<int>& parameters) const;
};

#endif
