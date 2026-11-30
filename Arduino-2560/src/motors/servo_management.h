#pragma once

enum PlatePosition {
    WHITE,
    RED,
    MIDDLE
};

void initServo();

void openDoor();
void closeDoor();

void sendPlateToPosition(PlatePosition position);