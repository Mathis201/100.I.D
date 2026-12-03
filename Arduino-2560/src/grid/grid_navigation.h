#pragma once
#include "game_defs.h"

void resetGridPosition(Position newPosition);
void requestPinDropPosition(Coord pinCoords);
void updateGridNavigation();
bool isAtPinTarget();