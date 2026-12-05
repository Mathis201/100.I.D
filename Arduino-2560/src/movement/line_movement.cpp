#include "line_movement.h"
#include "Arduino.h"
#include "Grille-Position/PID_follow_line.h"
#include "game_defs.h"
#include "sensors/line_follower.h"

constexpr int kSkipLineReadingDelay = 500;

static bool isCrossingLine;
static unsigned long moveStartTime;

static GridCoord currentCoords;
static GridCoord targetCoords;
static RobotOrientation movementOrientation;

void initLineMovement(GridCoord _currentCoords, GridCoord _wantedCoords, RobotOrientation _movementOrientation) {
    currentCoords = _currentCoords;
    targetCoords = _wantedCoords;
    movementOrientation = _movementOrientation;
    isCrossingLine = true;
    moveStartTime = millis();
};

void updateLineMovement() {
    Follow_line(Avance_Recule::Avance);

    // if not the same line as before and line detected on left and right
    if (!isCrossingLine &&
        isLineDetectedLeft(ton::black) &&
        isLineDetectedRight(ton::black) &&
        millis() >= (moveStartTime + kSkipLineReadingDelay)) {
        isCrossingLine = true;

        // change position based on orientation
        if (movementOrientation == RobotOrientation::X_POSITIVE) {
            Serial.println("X++");
            currentCoords.x += 1;
        } else if (movementOrientation == RobotOrientation::X_NEGATIVE) {
            Serial.println("X--");
            currentCoords.x -= 1;
        } else if (movementOrientation == RobotOrientation::Y_POSITIVE) {
            Serial.println("Y++");
            currentCoords.y += 1;
        } else if (movementOrientation == RobotOrientation::Y_NEGATIVE) {
            Serial.println("Y--");
            currentCoords.y -= 1;
        }
    }

    // count line as passed once both sensors have lost it
    if (!isLineDetectedLeft(ton::black) && !isLineDetectedRight(ton::black)) {
        isCrossingLine = false;
    }
}

bool isLineMovementDone() {
    if (movementOrientation == RobotOrientation::X_NEGATIVE || movementOrientation == RobotOrientation::X_POSITIVE) {
        if (currentCoords.x == targetCoords.x) {
            return true;
        }
    }

    if (movementOrientation == RobotOrientation::Y_NEGATIVE || movementOrientation == RobotOrientation::Y_POSITIVE) {
        if (currentCoords.y == targetCoords.y) {
            return true;
        }
    }

    return false;
}

GridCoord getLineMovementEndCoords() {
    return currentCoords;
}