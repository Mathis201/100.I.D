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

void sendPlateToPosition(PlatePosition position);

void sendGateToPosition(GatePosition state);

void testPuckDrop(PlatePosition position);

void testDropPuckSequence();