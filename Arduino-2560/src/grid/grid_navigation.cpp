#include "grid_navigation.h"
#include "Arduino.h"
#include "Grille-Position/PID_follow_line.h"
#include "game_defs.h"
#include "motors/motor_management.h"
#include "movement/turn_movement.h"
#include "sensors/line_follower.h"

enum class GridNavigationState {
    TURN_TO_X,
    MOVE_TO_X,
    TURN_TO_Y,
    MOVE_TO_Y,
    TURN_TO_FINAL,
    MOVE_TO_FINAL,
    AT_TARGET,
    FINISHED
};

constexpr int kSkipLineReadingDelay = 500;

static Position currentPosition;
static GridNavigationState currentNavigationState;
static Position targetPosition;

static RobotOrientation desiredTurnMovementOrientation;

static GridNavigationState lastNavigationState;
static bool justSwitchedState;

static bool isCrossingLine;

static unsigned long moveStartTime = 0;

static RobotOrientation getNextXOrientation(Coord currentCoords, Coord targetCoords) {
    if (currentCoords.x == targetCoords.x) {
        return RobotOrientation::NONE;
    }
    if (currentCoords.x < targetCoords.x) {
        return RobotOrientation::X_POSITIVE;
    }
    return RobotOrientation::X_NEGATIVE;
}

static RobotOrientation getNextYOrientation(Coord currentCoords, Coord targetCoords) {
    if (currentCoords.y == targetCoords.y) {
        return RobotOrientation::NONE;
    }
    if (currentCoords.y < targetCoords.y) {
        return RobotOrientation::Y_POSITIVE;
    }
    return RobotOrientation::Y_NEGATIVE;
}

void resetGridPosition(Position newPosition) {
    currentPosition = newPosition;
}

void requestPinDropPosition(Coord pinCoords) {
    Position newTarget;
    // if not first row, go one row back and face negative y so player can see dropped pin
    // if (pinCoords.y > 0) {
    //     newTarget.coordinates.x = pinCoords.x;
    //     newTarget.coordinates.y = pinCoords.y - 1;
    //     newTarget.orientation = RobotOrientation::Y_NEGATIVE;

    // } else if (pinCoords.y == 0) { // if first row, can't go further, have to go the sides
    //     newTarget.coordinates.y = 0;
    //     // if leftmost square wanted, go to right of square and face positive x to drop
    //     if (pinCoords.x == 0) {
    //         newTarget.coordinates.x = pinCoords.x + 1;
    //         newTarget.orientation = RobotOrientation::X_POSITIVE;
    //     } else if (pinCoords.x == kGridSize - 1) { // if rightmost square wanted, go to left of square and face negative x to drop
    //         newTarget.coordinates.x = pinCoords.x - 1;
    //         newTarget.orientation = RobotOrientation::X_NEGATIVE;
    //     } else { // if one of the middle squares, drop in same orientation we will be going in
    //         int xDiff = pinCoords.x - currentPosition.coordinates.x;
    //         // if one square to the left or to the right, can stay in x and look
    //         if (xDiff == -1) {
    //             newTarget.coordinates.x = currentPosition.coordinates.x;
    //             newTarget.orientation = RobotOrientation::X_POSITIVE;
    //         } else if (xDiff == 1) {
    //             newTarget.coordinates.x = currentPosition.coordinates.x;
    //             newTarget.orientation = RobotOrientation::X_NEGATIVE;
    //         } else if (xDiff >= 0) {
    //             // going towards positive x, need to overshoot by one square
    //             newTarget.coordinates.x = pinCoords.x + 1;
    //             newTarget.orientation = RobotOrientation::X_POSITIVE;
    //         } else if (xDiff < 0) {
    //             // going towards negative x, need to overshoot by one square
    //             newTarget.coordinates.x = pinCoords.x - 1;
    //             newTarget.orientation = RobotOrientation::X_NEGATIVE;
    //         }
    //     }
    // }

    // test
    newTarget.coordinates = pinCoords;
    newTarget.orientation = RobotOrientation::Y_NEGATIVE;

    targetPosition = newTarget;
    currentNavigationState = GridNavigationState::TURN_TO_X;
    lastNavigationState = currentNavigationState;
    justSwitchedState = true;
}

void updateGridNavigation() {
    switch (currentNavigationState) {
    case GridNavigationState::TURN_TO_X: {
        if (justSwitchedState) {
            desiredTurnMovementOrientation = getNextXOrientation(currentPosition.coordinates, targetPosition.coordinates);
            if (desiredTurnMovementOrientation == RobotOrientation::NONE) {
                currentNavigationState = GridNavigationState::MOVE_TO_X;
                break;
            }

            initTurnMovement(currentPosition.orientation, desiredTurnMovementOrientation);
        }

        updateTurnMovement();

        if (isTurnMovementDone()) {
            currentPosition.orientation = desiredTurnMovementOrientation;
            currentNavigationState = GridNavigationState::MOVE_TO_X;
        }
        break;
    }
    case GridNavigationState::MOVE_TO_X: {
        if (justSwitchedState) {
            // in case we're on a line after turning, say we're currently crossing a line
            isCrossingLine = true;
            moveStartTime = millis();
        }

        if (currentPosition.coordinates.x == targetPosition.coordinates.x) {
            currentNavigationState = GridNavigationState::TURN_TO_Y;
            break;
        }

        Follow_line(ton::black);

        // if not the same line as before and line detected on left and right
        if (!isCrossingLine &&
            isLineDetectedLeft(ton::black) &&
            isLineDetectedRight(ton::black) &&
            millis() >= (moveStartTime + kSkipLineReadingDelay)) {
            isCrossingLine = true;
            Serial.println("X++");
            // change position based on orientation
            if (currentPosition.orientation == RobotOrientation::X_POSITIVE) {
                currentPosition.coordinates.x += 1;
            } else if (currentPosition.orientation == RobotOrientation::X_NEGATIVE) {
                currentPosition.coordinates.x -= 1;
            }
        }

        // count line as passed once both sensors have lost it
        if (!isLineDetectedLeft(ton::black) && !isLineDetectedRight(ton::black)) {
            isCrossingLine = false;
        }

        break;
    }
    case GridNavigationState::TURN_TO_Y: {
        if (justSwitchedState) {
            desiredTurnMovementOrientation = getNextYOrientation(currentPosition.coordinates, targetPosition.coordinates);
            if (desiredTurnMovementOrientation == RobotOrientation::NONE) {
                currentNavigationState = GridNavigationState::MOVE_TO_Y;
                break;
            }

            initTurnMovement(currentPosition.orientation, desiredTurnMovementOrientation);
        }

        updateTurnMovement();

        if (isTurnMovementDone()) {
            currentPosition.orientation = desiredTurnMovementOrientation;
            currentNavigationState = GridNavigationState::MOVE_TO_Y;
        }
        break;
    }
    case GridNavigationState::MOVE_TO_Y: {
        if (justSwitchedState) {
            isCrossingLine = true;
            moveStartTime = millis();
        }

        if (currentPosition.coordinates.y == targetPosition.coordinates.y) {
            currentNavigationState = GridNavigationState::AT_TARGET;
            break;
        }

        Follow_line(ton::black);

        // if not the same line as before and line detected on left and right
        if (!isCrossingLine &&
            isLineDetectedLeft(ton::black) &&
            isLineDetectedRight(ton::black) &&
            millis() >= (moveStartTime + kSkipLineReadingDelay)) {
            isCrossingLine = true;
            Serial.println("Y++");
            // change position based on orientation
            if (currentPosition.orientation == RobotOrientation::Y_POSITIVE) {
                currentPosition.coordinates.y += 1;
            } else if (currentPosition.orientation == RobotOrientation::Y_NEGATIVE) {
                currentPosition.coordinates.y -= 1;
            }
        }

        // count line as passed once both sensors have lost it
        if (!isLineDetectedLeft(ton::black) && !isLineDetectedRight(ton::black)) {
            isCrossingLine = false;
        }

        break;
    }
    case GridNavigationState::TURN_TO_FINAL: {
        if (justSwitchedState) {
            if (currentPosition.orientation == targetPosition.orientation) {
                currentNavigationState = GridNavigationState::AT_TARGET;
            }
            initTurnMovement(currentPosition.orientation, targetPosition.orientation);
        }

        updateTurnMovement();

        if (isTurnMovementDone()) {
            currentPosition.orientation = targetPosition.orientation;
            currentNavigationState = GridNavigationState::AT_TARGET;
        }
        break;
    }
    case GridNavigationState::AT_TARGET: {
        stopMotors();
        currentNavigationState = GridNavigationState::FINISHED;
        break;
    }
    case GridNavigationState::FINISHED: {
        break;
    }
    }

    // if current not the same as last, means we just switched
    justSwitchedState = (currentNavigationState != lastNavigationState);

    lastNavigationState = currentNavigationState;
};

bool isAtPinTarget() {
    return currentNavigationState == GridNavigationState::FINISHED;
}