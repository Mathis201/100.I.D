#pragma once
#include "serial_messages.h"

enum class CharacteristicID {
    ALGORITHM_STRENGTH = static_cast<int>(SerialMessageID::ALGORITHM_STRENGTH),
    GAME_WINNER = static_cast<int>(SerialMessageID::GAME_WINNER),
    IS_NEW_GAME_REQUESTED = static_cast<int>(SerialMessageID::IS_NEW_GAME_REQUESTED),
    ROBOT_LAST_SHOT_COORDS = static_cast<int>(SerialMessageID::ROBOT_LAST_SHOT_COORDS),
    ROBOT_LAST_SHOT_RESULT = static_cast<int>(SerialMessageID::ROBOT_LAST_SHOT_RESULT),
    PLAYER_GRID = static_cast<int>(SerialMessageID::PLAYER_GRID),
    PLAYER_LAST_SHOT_COORDS = static_cast<int>(SerialMessageID::PLAYER_LAST_SHOT_COORDS),
    PLAYER_LAST_SHOT_RESULT = static_cast<int>(SerialMessageID::PLAYER_LAST_SHOT_RESULT),
    _COUNT
};