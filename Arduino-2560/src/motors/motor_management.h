#pragma once
#include "game_defs.h"

constexpr float kMaxSpeed = 600; // mm / s
constexpr float kAccel = 600;    // mm / s ^ 2

void updateMotorInfo(float currentTimeMs);
void stopMotors();

float getLeftMotorPosition();
float getRightMotorPosition();

bool areProfilesDone();
void updateMotorProfiles();

void requestStraightDistance(float distanceMm, float targetEndVelocity = 0.0, float maxSpeed = kMaxSpeed, float accel = kAccel);
void requestTurnDegrees(float degrees, float maxSpeed = kMaxSpeed, float accel = kAccel);
void requestOrientation(RobotOrientation currentOrientation, RobotOrientation requestedOrientation);

void decelerateToStop();

float getAngleSince(float referenceLeftPosition, float referenceRightPosition);
