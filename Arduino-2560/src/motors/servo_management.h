#pragma once

enum PlatePosition {
    WHITE,
    RED,
    MIDDLE
};

enum GatePosition {
    OPEN,
    CLOSE,
};

void initServo();

void openDoor();
void closeDoor();

void sendPlateToPosition(PlatePosition position);

void gatePosition(GatePosition state);