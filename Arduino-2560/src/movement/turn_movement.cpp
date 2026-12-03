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

constexpr int kForwardOffset = -30;
constexpr int kTurnAngleOffset = 20;
constexpr float kTurnLineCheckThreshold = 0.25;

static TurnMovementState currentTurnState;
static TurnMovementState lastTurnState;
static bool justSwitchedState;

static ton targetLineColor;
static int targetAngleDelta;

static float leftPositionRef;
static float rightPositionRef;

static int lastTurnOffset = 0;

void initTurnMovement(RobotOrientation robotOrientation, RobotOrientation wantedOrientation) {
    if (robotOrientation == wantedOrientation) {
        currentTurnState = TurnMovementState::FINISHED;
        return;
    }

    if (wantedOrientation == RobotOrientation::X_POSITIVE || wantedOrientation == RobotOrientation::X_NEGATIVE) {
        targetLineColor = ton::white;
    } else {
        targetLineColor = ton::black;
    }

    targetAngleDelta = getOrientationDegreeDelta(robotOrientation, wantedOrientation);
    currentTurnState = TurnMovementState::OFFSET_FORWARD;
    lastTurnState = currentTurnState;
    justSwitchedState = true;
}

void updateTurnMovement() {
    switch (currentTurnState) {
    case TurnMovementState::OFFSET_FORWARD:
        if (justSwitchedState) {
            requestStraightDistance(kForwardOffset);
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
            int offset = targetAngleDelta > 0 ? kTurnAngleOffset : -kTurnAngleOffset;
            requestTurnDegrees(targetAngleDelta + offset, kTurnSpeed);
            lastTurnOffset = offset;
        }

        updateMotorProfiles();

        if (abs(getAngleSince(leftPositionRef, rightPositionRef)) >= abs(kTurnLineCheckThreshold * targetAngleDelta)) {
            currentTurnState = TurnMovementState::FIND_LINE;
            Serial.println("Switch to find line");
        }

        break;
    }

    case TurnMovementState::FIND_LINE: {
        updateMotorProfiles();

        if (isLineDetectedLeft(targetLineColor) || isLineDetectedMiddle(targetLineColor) || isLineDetectedRight(targetLineColor)) {
            Serial.println("Turn: line detected");
            Serial.println(targetLineColor);
            stopMotors();
            currentTurnState = TurnMovementState::FINISHED;
        } else if (areProfilesDone()) {
            currentTurnState = TurnMovementState::TURN_BACK;
        }
        break;
    }

    case TurnMovementState::TURN_BACK: {
        if (justSwitchedState) {
            requestTurnDegrees(-lastTurnOffset * 2);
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