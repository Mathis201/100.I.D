#pragma once
#include "game_defs.h"

void resetGridPosition(Position newPosition);
void requestPinDropPosition(GridCoord pinCoords);
void updateGridNavigation();
bool isGridMovementFinished();
void requestLeaveGrid();