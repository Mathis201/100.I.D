#include "turn_movement.h"
#include "Arduino.h"
#include "game_defs.h"
#include "motors/helpers.h"
#include "motors/motor_management.h"
#include "sensors/line_follower.h"

enum class TurnMovementState {
    BACK_UP_TO_LINE,
    OFFSET_FORWARD,
    START_TURN,
    FIND_LINE,
    TURN_BACK,
    FINISHED
};

constexpr float kBackUpMaxDistance = -100;

constexpr float kMovementSpeed = 100;
constexpr float kMovementAccel = 300;

constexpr int kForwardOffset = 20;
constexpr int kTurnAngleOffset = 50;
constexpr float kTurnLineCheckThreshold = 0.85;

static TurnMovementState currentTurnState;
static TurnMovementState lastTurnState;
static bool justSwitchedState;

static ton targetLineColor;
static int targetAngleDelta;

static float leftPositionRef;
static float rightPositionRef;

static int movementForwardOffset;
static int movementAngleOffset;

static bool isTurningLeft;

static int numLinesSeen;
static bool currentlyOnLine;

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
        movementAngleOffset = kTurnAngleOffset;
        isTurningLeft = true;
    } else {
        movementForwardOffset = -kForwardOffset;
        movementAngleOffset = -kTurnAngleOffset;
        isTurningLeft = false;
    }
    currentTurnState = TurnMovementState::BACK_UP_TO_LINE;
    lastTurnState = currentTurnState;
    justSwitchedState = true;
}

void updateTurnMovement() {
    switch (currentTurnState) {
    case TurnMovementState::BACK_UP_TO_LINE: {
        if (justSwitchedState) {
            requestStraightDistance(kBackUpMaxDistance, 0.0, kMovementSpeed, kMovementAccel);
        }

        updateMotorProfiles();

        int numberSeen = 0;
        if (isLineDetectedLeft(ton::black)) {
            numberSeen += 1;
        }
        if (isLineDetectedMiddle(ton::black)) {
            numberSeen += 1;
        }
        if (isLineDetectedRight(ton::black)) {
            numberSeen += 1;
        }

        if (numberSeen >= 3 || areProfilesDone()) {
            stopMotors();
            currentTurnState = TurnMovementState::OFFSET_FORWARD;
            // Serial.println("Found line");
        }

        break;
    }

    case TurnMovementState::OFFSET_FORWARD: {
        if (justSwitchedState) {
            requestStraightDistance(movementForwardOffset, 0, kMovementSpeed, kMovementAccel);
        }

        updateMotorProfiles();

        if (areProfilesDone()) {
            currentTurnState = TurnMovementState::START_TURN;
        }

        break;
    }

    case TurnMovementState::START_TURN: {
        if (justSwitchedState) {
            leftPositionRef = getLeftMotorPosition();
            rightPositionRef = getRightMotorPosition();
            requestTurnDegrees(targetAngleDelta + movementAngleOffset, kMovementSpeed, kMovementAccel);
        }

        updateMotorProfiles();

        if (abs(getAngleSince(leftPositionRef, rightPositionRef)) >= abs(kTurnLineCheckThreshold * (float)targetAngleDelta)) {
            currentTurnState = TurnMovementState::FIND_LINE;
            // Serial.println("Switch to find line");
        }

        break;
    }

    case TurnMovementState::FIND_LINE: {
        if (justSwitchedState) {
            numLinesSeen = 0;
            currentlyOnLine = false;
        }

        updateMotorProfiles();
        if ((!isTurningLeft &&
             isLineDetectedLeft(targetLineColor)) ||
            (isTurningLeft &&
             ((numLinesSeen == 0 && isLineDetectedRight(targetLineColor)) ||
              (numLinesSeen == 1 && isLineDetectedMiddle(targetLineColor))))) {
            if (!currentlyOnLine) {
                numLinesSeen += 1;
                currentlyOnLine = true;
            }

        } else {
            currentlyOnLine = false;
        }

        if ((numLinesSeen == 1 && !isTurningLeft) || (numLinesSeen == 2 && isTurningLeft)) {
            stopMotors();
            currentTurnState = TurnMovementState::FINISHED;
        } else if (areProfilesDone()) {
            currentTurnState = TurnMovementState::TURN_BACK;
        }
        break;
    }

    case TurnMovementState::TURN_BACK: {
        if (justSwitchedState) {
            requestTurnDegrees(-movementAngleOffset * 2);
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