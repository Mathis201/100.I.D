#pragma once
#include "game_defs.h"

void initTurnMovement(RobotOrientation robotOrientation, RobotOrientation wantedOrientation);
void updateTurnMovement();
bool isTurnMovementDone();
RobotOrientation getTurnMovementEndOrientation();