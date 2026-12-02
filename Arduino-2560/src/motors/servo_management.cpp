#include "servo_management.h"
#include <LibRobus.h>

constexpr int indexDoor = 0;  // Servo qui ouvre la porte de la rampe
constexpr int indexPlate = 1; // Servo pour choisir quel pastille rouge ou blanc et porter à la rampe

constexpr int kPlateWhiteAngle = 40;
constexpr int kPlateMiddleAngle = 90;
constexpr int kPlateRedAngle = 140;
constexpr int kGateOpen = 10;
constexpr int kGateClose = 40;

constexpr int kMiddleMovementOffset = 10;

PlatePosition lastPlatePosition;
GatePosition lastGatePosition;

void initServo() {
    SERVO_Enable(indexDoor);
    SERVO_Enable(indexPlate);

    lastPlatePosition = MIDDLE;
    sendPlateToPosition(MIDDLE);
}

void openDoor() { // Ouvre la porte pour faire tomber la pastille
    // SERVO_SetAngle(0,90); // je dois mettre le servo en position zero avant de set un angle
}

void closeDoor() { // Ferme la porte
    // SERVO_SetAngle(0,0); // Meme chose doit trouver le set point
}

void sendPlateToPosition(PlatePosition position) {
    if (position == MIDDLE) {
        int offset = 0;
        if (lastPlatePosition == RED) {
            offset = -10;
        } else if (lastPlatePosition == WHITE) {
            offset = 10;
        }
        SERVO_SetAngle(indexPlate, kPlateMiddleAngle + offset);

    } else if (position == WHITE) {
        SERVO_SetAngle(indexPlate, kPlateWhiteAngle);

    } else if (position == RED) {
        SERVO_SetAngle(indexPlate, kPlateRedAngle);
    }

    lastPlatePosition = position;
}

void gatePosition(GatePosition state) {
    if (state == OPEN) {
        SERVO_SetAngle(indexDoor, kGateOpen);

    } else if (state == CLOSE) {
        SERVO_SetAngle(indexDoor, kGateClose);
    }

    lastGatePosition = state;

}