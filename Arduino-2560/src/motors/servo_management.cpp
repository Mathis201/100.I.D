#include "servo_management.h"
#include <LibRobus.h>

constexpr int indexDoor = 0;  // Servo qui ouvre la porte de la rampe
constexpr int indexPlate = 1; // Servo pour choisir quel pastille rouge ou blanc et porter à la rampe

constexpr int kPlateWhiteAngle = 40;
constexpr int kPlateMiddleAngle = 85;
constexpr int kPlateRedAngle = 140;
constexpr int kGateOpen = 115;
constexpr int kGateClose = 155;

constexpr int kMiddleMovementOffset = 5;

PlatePosition lastPlatePosition;
GatePosition lastGatePosition;

void initServo() {
    SERVO_Enable(indexDoor);
    SERVO_Enable(indexPlate);

    lastPlatePosition = MIDDLE;
    sendPlateToPosition(MIDDLE);
    sendGateToPosition(CLOSE);
}

void sendPlateToPosition(PlatePosition position) {
    if (position == MIDDLE) {
        int offset = 0;
        if (lastPlatePosition == RED) {
            offset = -kMiddleMovementOffset;
        } else if (lastPlatePosition == WHITE) {
            offset = kMiddleMovementOffset;
        }
        SERVO_SetAngle(indexPlate, kPlateMiddleAngle + offset);

    } else if (position == WHITE) {
        SERVO_SetAngle(indexPlate, kPlateWhiteAngle);

    } else if (position == RED) {
        SERVO_SetAngle(indexPlate, kPlateRedAngle);
    }

    lastPlatePosition = position;
}

void sendGateToPosition(GatePosition state) {
    if (state == OPEN) {
        SERVO_SetAngle(indexDoor, kGateOpen);

    } else if (state == CLOSE) {
        SERVO_SetAngle(indexDoor, kGateClose);
    }

    lastGatePosition = state;

}

void testDropPuckSequence(){ // fonction bloquante a utiliser seulement pour tests
    while(true){
        sendPlateToPosition(RED);
        delay(500);
        sendPlateToPosition(MIDDLE);
        delay(1000);
        sendGateToPosition(OPEN);
        delay(500);
        sendGateToPosition(CLOSE);
        delay(500);
        sendPlateToPosition(WHITE);
        delay(500);
        sendPlateToPosition(MIDDLE);
        delay(1000);
        sendGateToPosition(OPEN);
        delay(500);
        sendGateToPosition(CLOSE);
        delay(500);
    }
}

void testPuckDrop(PlatePosition position){ // fonction bloquante a utiliser seulement pour tests
    sendPlateToPosition(position);
    delay(500);
    sendPlateToPosition(MIDDLE);
    delay(1000);
    sendGateToPosition(OPEN);
    delay(500);
    sendGateToPosition(CLOSE);
}
