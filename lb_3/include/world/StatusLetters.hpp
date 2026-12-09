#ifndef ROBOT_GAME_WORLD_STATUS_LETTERS_HPP_
#define ROBOT_GAME_WORLD_STATUS_LETTERS_HPP_

#include "statuses/StatusType.hpp"

char statusToLetter(StatusType type);
bool letterToStatus(char letter, StatusType& type);

#endif
