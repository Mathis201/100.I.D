#include "grid_navigation.h"
#include "game_defs.h"
#include "motors/motor_management.h"
#include "movement/line_movement.h"
#include "movement/turn_movement.h"

enum class GridNavigationState {
    TURN_TO_X,
    MOVE_TO_X,
    TURN_TO_Y,
    MOVE_TO_Y,
    AT_TARGET,
    FINISHED
};

static Position currentPosition;
static GridNavigationState currentNavigationState;

static GridCoord targetPinCoords;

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

void resetGridPosition(Position newPosition) {
    currentPosition = newPosition;
}

void requestPinDropPosition(GridCoord pinCoords) {
    targetPinCoords = pinCoords;

    currentNavigationState = GridNavigationState::TURN_TO_X;
    lastNavigationState = currentNavigationState;
    justSwitchedState = true;
}

void updateGridNavigation() {
    switch (currentNavigationState) {
    case GridNavigationState::TURN_TO_X: {
        if (justSwitchedState) {
            RobotOrientation desiredOrientation = getNextXOrientation(currentPosition.coordinates, targetPinCoords);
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
            initLineMovement(currentPosition.coordinates, targetPinCoords, currentPosition.orientation);
        }

        updateLineMovement();

        if (isLineMovementDone()) {
            currentPosition.coordinates = getLineMovementEndCoords();
            currentNavigationState = GridNavigationState::TURN_TO_Y;
        }

        break;
    }
    case GridNavigationState::TURN_TO_Y: {
        if (justSwitchedState) {
            RobotOrientation desiredOrientation = getNextYOrientation(currentPosition.coordinates, targetPinCoords);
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
            initLineMovement(currentPosition.coordinates, targetPinCoords, currentPosition.orientation);
        }

        updateLineMovement();

        if (isLineMovementDone()) {
            currentPosition.coordinates = getLineMovementEndCoords();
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