#include "turn_movement.h"
#include "Arduino.h"
#include "game_defs.h"
#include "motors/helpers.h"
#include "motors/motor_management.h"
#include "sensors/line_follower.h"

enum class TurnMovementState {
    OFFSET_FORWARD,
    START_TURN,
    FIND_LINE,
    TURN_BACK,
    FINISHED
};

constexpr float kTurnSpeed = 100;

constexpr int kForwardOffset = 20;
constexpr int kTurnAngleOffset = 10;
constexpr float kTurnLineCheckThreshold = 0.85;

static TurnMovementState currentTurnState;
static TurnMovementState lastTurnState;
static bool justSwitchedState;

static ton targetLineColor;
static int targetAngleDelta;

static float leftPositionRef;
static float rightPositionRef;

static int movementTurnOffset = 0;
static int movementForwardOffset = 0;

static RobotOrientation wantedOrientation;

void initTurnMovement(RobotOrientation robotOrientation, RobotOrientation _wantedOrientation) {
    wantedOrientation = _wantedOrientation;
    if (robotOrientation == wantedOrientation) {
        currentTurnState = TurnMovementState::FINISHED;
        return;
    }

    targetLineColor = ton::black;

    targetAngleDelta = getOrientationDegreeDelta(robotOrientation, wantedOrientation);
    if (targetAngleDelta > 0) {
        movementForwardOffset = kForwardOffset;
        movementTurnOffset = kTurnAngleOffset;
    } else {
        movementForwardOffset = -kForwardOffset;
        movementTurnOffset = -kTurnAngleOffset;
    }
    currentTurnState = TurnMovementState::OFFSET_FORWARD;
    lastTurnState = currentTurnState;
    justSwitchedState = true;
}

void updateTurnMovement() {
    switch (currentTurnState) {
    case TurnMovementState::OFFSET_FORWARD:
        if (justSwitchedState) {
            requestStraightDistance(movementForwardOffset);
        }

        updateMotorProfiles();

        if (areProfilesDone()) {
            currentTurnState = TurnMovementState::START_TURN;
        }

        break;

    case TurnMovementState::START_TURN: {
        if (justSwitchedState) {
            leftPositionRef = getLeftMotorPosition();
            rightPositionRef = getRightMotorPosition();
            requestTurnDegrees(targetAngleDelta + movementTurnOffset, kTurnSpeed);
        }

        updateMotorProfiles();

        if (abs(getAngleSince(leftPositionRef, rightPositionRef)) >= abs(kTurnLineCheckThreshold * (float)targetAngleDelta)) {
            currentTurnState = TurnMovementState::FIND_LINE;
            Serial.println("Switch to find line");
        }

        break;
    }

    case TurnMovementState::FIND_LINE: {
        updateMotorProfiles();

        if (isLineDetectedMiddle(targetLineColor) ||
            (isLineDetectedLeft(targetLineColor) && movementForwardOffset < 0) ||  // turning towards right
            (isLineDetectedRight(targetLineColor) && movementForwardOffset > 0)) { // turning towards left
            Serial.println("Turn: line detected");
            stopMotors();
            currentTurnState = TurnMovementState::FINISHED;
        } else if (areProfilesDone()) {
            currentTurnState = TurnMovementState::TURN_BACK;
        }
        break;
    }

    case TurnMovementState::TURN_BACK: {
        if (justSwitchedState) {
            requestTurnDegrees(-kTurnAngleOffset * 2);
        }

        updateMotorProfiles();

        if (areProfilesDone()) {
            currentTurnState = TurnMovementState::FINISHED;
        }

        break;
    }
    case TurnMovementState::FINISHED:
    default:
        break;
    }

    // if last not the same as current, switch just occurred
    justSwitchedState = currentTurnState != lastTurnState;

    lastTurnState = currentTurnState;
}

bool isTurnMovementDone() {
    return currentTurnState == TurnMovementState::FINISHED;
}

RobotOrientation getTurnMovementEndOrientation() {
    return wantedOrientation;
}