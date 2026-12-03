#pragma once
#include "game_defs.h"

static int orientationToDegrees(RobotOrientation orientation) {
    switch (orientation) {
    case RobotOrientation::Y_NEGATIVE:
        return 0;
    case RobotOrientation::X_NEGATIVE:
        return 90;
    case RobotOrientation::X_POSITIVE:
        return -90;
    case RobotOrientation::Y_POSITIVE:
        return 180;
    default:
        return 0;
    }
}

static int getOrientationDegreeDelta(RobotOrientation currentOrientation, RobotOrientation requestedOrientation) {
    int currentDegrees = orientationToDegrees(currentOrientation);
    int requestedDegrees = orientationToDegrees(requestedOrientation);

    int delta = requestedDegrees - currentDegrees;
    // wrap around if too big
    if (delta > 180) {
        delta = 180 - delta;
    } else if (delta < -180) {
        delta = 360 + delta;
    }

    return delta;
}