#include "grid_positioning.h"

Coord currentCoord;
Orientation currentOrientation = PositiveY;

Coord targetCoord;

void resetGridPosition() {
    currentCoord = Coord{0, 0};
    currentOrientation = PositiveY;
}

void requestGridPosition(Coord target) {
    targetCoord = target;
}