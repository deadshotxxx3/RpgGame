#ifndef ROBOT_GAME_SAVE_SAVE_SYSTEM_HPP_
#define ROBOT_GAME_SAVE_SAVE_SYSTEM_HPP_

#include "game/GameState.hpp"
#include "save/GameStateReader.hpp"
#include "save/GameStateWriter.hpp"
#include <string>

struct SlotInfo {
	bool exists = false;
	bool isReadable = false;
	std::string modeName;
	int levelNumber = 0;
};

class SaveSystem {
public:
	static constexpr int kSlotsCount = 3;

	void save(const GameState& state, int slot) const;
	GameState load(int slot) const;
	SlotInfo getSlotInfo(int slot) const;

private:
	GameStateWriter writer_;
	GameStateReader reader_;

	static std::string getSlotPath(int slot);
	static std::string computeChecksum(const std::string& text);
};

#endif
