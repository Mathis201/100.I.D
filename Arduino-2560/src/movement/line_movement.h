#pragma once
#include "game_defs.h"

void initLineMovement(GridCoord currentCoords, GridCoord wantedCoords, RobotOrientation movementOrientation);
void updateLineMovement();
bool isLineMovementDone();
GridCoord getLineMovementEndCoords();