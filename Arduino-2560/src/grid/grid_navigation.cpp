#include "grid_navigation.h"
#include "Arduino.h"
#include "game_defs.h"
#include "motors/motor_management.h"
#include "movement/line_movement.h"
#include "movement/turn_movement.h"

enum class GridNavigationState {
    TURN_TO_Y,
    MOVE_TO_Y,
    TURN_TO_X,
    MOVE_TO_X,
    // TURN_TO_FINAL,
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

void switchNavigationState(GridNavigationState newState) {
    // Serial.print("Switched grid navigation state to ");
    // Serial.println((int)newState);
    currentNavigationState = newState;
}

void resetGridPosition(Position newPosition) {
    currentPosition = newPosition;
    switchNavigationState(GridNavigationState::FINISHED);
}

void requestPinDropPosition(GridCoord pinCoords) {
    // if at rightmost column and first actual column requested, need to go to leftmost first
    if (currentPosition.coordinates.x == kGridSize && pinCoords.x == 0) {
        currentTargetCoords = GridCoord{-1, pinCoords.y};
        finalTargetCoords = getPinDropCoord(pinCoords, -1);
        // if at leftmost column and last actual column requested, need to go to rightmost first
    } else if (currentPosition.coordinates.x == -1 && pinCoords.x == kGridSize - 1) {
        currentTargetCoords = GridCoord{kGridSize, pinCoords.y};
        finalTargetCoords = getPinDropCoord(pinCoords, kGridSize);
    } else {
        currentTargetCoords = getPinDropCoord(pinCoords, currentPosition.coordinates.x);
        finalTargetCoords = currentTargetCoords;
    }

    switchNavigationState(GridNavigationState::TURN_TO_Y);
    lastNavigationState = currentNavigationState;
    justSwitchedState = true;
}

void requestLeaveGrid() {
    int xTarget;
    int finalY;

    // move to rightmost or leftmost square based on orientation
    if (currentPosition.orientation == RobotOrientation::X_POSITIVE) {
        xTarget = kGridSize;
        // prioritize moving 1 towards positive y (means turning right),
        // but if can't because at end then go 1 towards negative
        if (currentPosition.coordinates.y == kGridSize - 1) {
            finalY = currentPosition.coordinates.y - 1;
        } else {
            finalY = currentPosition.coordinates.y + 1;
        }
    } else {
        xTarget = -1;
        // prioritize moving 1 towards negative y (means turning right),
        // but if can't because at end then go 1 towards positive
        if (currentPosition.coordinates.y == 0) {
            finalY = currentPosition.coordinates.y + 1;
        } else {
            finalY = currentPosition.coordinates.y - 1;
        }
    }

    currentTargetCoords = GridCoord{xTarget, currentPosition.coordinates.y};
    finalTargetCoords = GridCoord{xTarget, finalY};

    switchNavigationState(GridNavigationState::TURN_TO_Y);
    lastNavigationState = currentNavigationState;
    justSwitchedState = true;
}

void switchToNextTargetState() {
    // if not yet at final target, restart a movement loop to with final target
    if (currentPosition.coordinates.x != finalTargetCoords.x ||
        currentPosition.coordinates.y != finalTargetCoords.y) {
        currentTargetCoords = finalTargetCoords;
        switchNavigationState(GridNavigationState::TURN_TO_Y);
    } else {
        // // if finished outside of grid, turn to avoid covering the grid
        // if (currentPosition.coordinates.x == -1 || currentPosition.coordinates.x == kGridSize) {
        //     currentNavigationState = GridNavigationState::TURN_TO_FINAL;
        // } else {
        switchNavigationState(GridNavigationState::AT_TARGET);
        // }
    }
}

void updateGridNavigation() {
    switch (currentNavigationState) {
    case GridNavigationState::TURN_TO_Y: {
        if (justSwitchedState) {
            RobotOrientation desiredOrientation = getNextYOrientation(currentPosition.coordinates, currentTargetCoords);
            if (desiredOrientation == RobotOrientation::NONE) {
                switchNavigationState(GridNavigationState::MOVE_TO_Y);
                break;
            }

            initTurnMovement(currentPosition.orientation, desiredOrientation);
        }

        updateTurnMovement();

        if (isTurnMovementDone()) {
            currentPosition.orientation = getTurnMovementEndOrientation();
            switchNavigationState(GridNavigationState::MOVE_TO_Y);
        }
        break;
    }
    case GridNavigationState::MOVE_TO_Y: {
        if (justSwitchedState) {
            if (currentPosition.coordinates.y == currentTargetCoords.y) {
                switchNavigationState(GridNavigationState::TURN_TO_X);
                break;
            }

            initLineMovement(currentPosition.coordinates, currentTargetCoords, currentPosition.orientation);
        }

        updateLineMovement();

        if (isLineMovementDone()) {
            currentPosition.coordinates = getLineMovementEndCoords();
            switchNavigationState(GridNavigationState::TURN_TO_X);
        }

        break;
    }
    case GridNavigationState::TURN_TO_X: {
        if (justSwitchedState) {
            RobotOrientation desiredOrientation = getNextXOrientation(currentPosition.coordinates, currentTargetCoords);

            if (desiredOrientation == RobotOrientation::NONE) {
                switchNavigationState(GridNavigationState::MOVE_TO_X);
                break;
            }

            initTurnMovement(currentPosition.orientation, desiredOrientation);
        }

        updateTurnMovement();

        if (isTurnMovementDone()) {
            currentPosition.orientation = getTurnMovementEndOrientation();
            switchNavigationState(GridNavigationState::MOVE_TO_X);
        }
        break;
    }
    case GridNavigationState::MOVE_TO_X: {
        if (justSwitchedState) {
            if (currentPosition.coordinates.x == currentTargetCoords.x) {
                switchToNextTargetState();
                break;
            }

            initLineMovement(currentPosition.coordinates, currentTargetCoords, currentPosition.orientation);
        }

        updateLineMovement();

        if (isLineMovementDone()) {
            currentPosition.coordinates = getLineMovementEndCoords();
            switchToNextTargetState();
        }

        break;
    }
    // case GridNavigationState::TURN_TO_FINAL: {
    //     if (justSwitchedState) {
    //         // always turn to face upwards
    //         initTurnMovement(currentPosition.orientation, RobotOrientation::Y_NEGATIVE);
    //     }

    //     updateTurnMovement();

    //     if (isTurnMovementDone()) {
    //         currentPosition.orientation = getTurnMovementEndOrientation();
    //         currentNavigationState = GridNavigationState::AT_TARGET;
    //     }
    //     break;
    // }
    case GridNavigationState::AT_TARGET: {
        stopMotors();
        switchNavigationState(GridNavigationState::FINISHED);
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