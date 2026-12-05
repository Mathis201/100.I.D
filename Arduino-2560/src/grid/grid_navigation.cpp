#include "grid_navigation.h"
#include "Arduino.h"
#include "game_defs.h"
#include "motors/motor_management.h"
#include "movement/line_movement.h"
#include "movement/turn_movement.h"

enum class GridNavigationState {
    TURN_TO_X,
    MOVE_TO_X,
    TURN_TO_Y,
    MOVE_TO_Y,
    TURN_TO_FINAL,
    AT_TARGET,
    FINISHED
};

static Position currentPosition;
static GridNavigationState currentNavigationState;

static GridCoord currentTargetCoords;
static GridCoord finalTargetCoords;

static GridNavigationState lastNavigationState;
static bool justSwitchedState;

static RobotOrientation getNextXOrientation(GridCoord currentCoords, GridCoord targetCoords) {
    if (currentCoords.x == targetCoords.x) {
        return RobotOrientation::NONE;
    }
    if (currentCoords.x < targetCoords.x) {
        return RobotOrientation::X_POSITIVE;
    }
    return RobotOrientation::X_NEGATIVE;
}

static RobotOrientation getNextYOrientation(GridCoord currentCoords, GridCoord targetCoords) {
    if (currentCoords.y == targetCoords.y) {
        return RobotOrientation::NONE;
    }
    if (currentCoords.y < targetCoords.y) {
        return RobotOrientation::Y_POSITIVE;
    }
    return RobotOrientation::Y_NEGATIVE;
}

static GridCoord getPinDropCoord(GridCoord pinCoord, int startX) {
    // if leftmost, offset by two to the right
    if (startX == -1) {
        return GridCoord{pinCoord.x + 2, pinCoord.y};
        // if rightmost, offset by two to the left
    } else if (startX == kGridSize) {
        return GridCoord{pinCoord.x - 2, pinCoord.y};
    }

    return GridCoord{-1, 0};
}

void resetGridPosition(Position newPosition) {
    currentPosition = newPosition;
    currentNavigationState = GridNavigationState::FINISHED;
}

void requestPinDropPosition(GridCoord pinCoords) {
    // if at rightmost column and first actual column requested, need to go to leftmost first
    if (false /* currentPosition.coordinates.x == kGridSize && pinCoords.x == 0 */) {
        currentTargetCoords = GridCoord{-1, pinCoords.y};
        finalTargetCoords = getPinDropCoord(pinCoords, -1);
        // if at leftmost column and last actual column requested, need to go to rightmost first
    } else if (false /* currentPosition.coordinates.x == -1 && pinCoords.x == kGridSize - 1 */) {
        currentTargetCoords = GridCoord{kGridSize, pinCoords.y};
        finalTargetCoords = getPinDropCoord(pinCoords, kGridSize);
    } else {
        currentTargetCoords = getPinDropCoord(pinCoords, currentPosition.coordinates.x);
        finalTargetCoords = currentTargetCoords;
    }

    currentNavigationState = GridNavigationState::TURN_TO_Y;
    lastNavigationState = currentNavigationState;
    justSwitchedState = true;
}

void requestLeaveGrid() {
    // GridCoord newTarget;
    // if (currentPosition.orientation == RobotOrientation::X_POSITIVE) {
    //     newTarget.y = currentPosition.coordinates.y;
    //     newTarget.x = kGridSize; // go to rightmost column (out of grid)
    // } else {
    //     newTarget.y = currentPosition.coordinates.y;
    //     newTarget.x = -1; // go to leftmost column (out of grid)
    // }

    // currentTargetCoords = newTarget;
    // finalTargetCoords = currentTargetCoords;

    // currentNavigationState = GridNavigationState::TURN_TO_Y;
    // lastNavigationState = currentNavigationState;
    // justSwitchedState = true;
}

void updateGridNavigation() {
    switch (currentNavigationState) {
    case GridNavigationState::TURN_TO_Y: {
        if (justSwitchedState) {
            RobotOrientation desiredOrientation = getNextYOrientation(currentPosition.coordinates, currentTargetCoords);
            if (desiredOrientation == RobotOrientation::NONE) {
                currentNavigationState = GridNavigationState::MOVE_TO_Y;
                break;
            }

            initTurnMovement(currentPosition.orientation, desiredOrientation);
        }

        updateTurnMovement();

        if (isTurnMovementDone()) {
            currentPosition.orientation = getTurnMovementEndOrientation();
            currentNavigationState = GridNavigationState::MOVE_TO_Y;
        }
        break;
    }
    case GridNavigationState::MOVE_TO_Y: {
        if (justSwitchedState) {
            initLineMovement(currentPosition.coordinates, currentTargetCoords, currentPosition.orientation);
        }

        updateLineMovement();

        if (isLineMovementDone()) {
            currentPosition.coordinates = getLineMovementEndCoords();
            currentNavigationState = GridNavigationState::TURN_TO_X;
        }

        break;
    }
    case GridNavigationState::TURN_TO_X: {
        if (justSwitchedState) {
            RobotOrientation desiredOrientation = getNextXOrientation(currentPosition.coordinates, currentTargetCoords);
            Serial.println((int)desiredOrientation);
            if (desiredOrientation == RobotOrientation::NONE) {
                currentNavigationState = GridNavigationState::MOVE_TO_X;
                break;
            }

            initTurnMovement(currentPosition.orientation, desiredOrientation);
        }

        updateTurnMovement();

        if (isTurnMovementDone()) {
            currentPosition.orientation = getTurnMovementEndOrientation();
            currentNavigationState = GridNavigationState::MOVE_TO_X;
        }
        break;
    }
    case GridNavigationState::MOVE_TO_X: {
        if (justSwitchedState) {
            initLineMovement(currentPosition.coordinates, currentTargetCoords, currentPosition.orientation);
        }

        updateLineMovement();

        if (isLineMovementDone()) {
            currentPosition.coordinates = getLineMovementEndCoords();
            if (currentPosition.coordinates.x != finalTargetCoords.x ||
                currentPosition.coordinates.y != finalTargetCoords.y) {
                currentTargetCoords = finalTargetCoords;
                currentNavigationState = GridNavigationState::TURN_TO_Y;
            } else {
                currentNavigationState = GridNavigationState::AT_TARGET;
            }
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

bool isGridMovementFinished() {
    return currentNavigationState == GridNavigationState::FINISHED;
}