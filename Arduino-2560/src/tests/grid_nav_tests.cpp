#include "grid_nav_tests.h"
#include "Arduino.h"
#include "grid/grid_navigation.h"
#include "motors/motor_management.h"
#include "motors/servo_management.h"
#include "sensors/line_follower.h"

void runTestUntilOver() {
    while (!isGridMovementFinished()) {
        updateGridNavigation();
        updateMotorInfo(millis());
        updateLineFollower();
    }
}

void turnNeg90Test() {
    resetGridPosition(Position{{-1, 7}, RobotOrientation::Y_NEGATIVE});
    requestPinDropPosition(GridCoord{0, 7});

    runTestUntilOver();

    Serial.println("Turn -90 test done.");
}

void turnNeg180Test() {
    resetGridPosition(Position{{-1, 7}, RobotOrientation::X_NEGATIVE});
    requestPinDropPosition(GridCoord{0, 7});

    runTestUntilOver();

    Serial.println("Turn -180 test done.");
}

void turn90Test() {
    resetGridPosition(Position{{-1, 7}, RobotOrientation::Y_POSITIVE});
    requestPinDropPosition(GridCoord{0, 7});

    runTestUntilOver();

    Serial.println("Turn +90 test done.");
}

void leaveGridToRightNormalTest() {
    resetGridPosition(Position{{-1, 7}, RobotOrientation::Y_NEGATIVE});

    requestPinDropPosition(GridCoord{3, 6});
    runTestUntilOver();

    delay(2000);

    requestLeaveGrid();
    runTestUntilOver();
}

void leaveGridToRightBottomTest() {
    resetGridPosition(Position{{-1, 7}, RobotOrientation::Y_NEGATIVE});

    requestPinDropPosition(GridCoord{3, 7});
    runTestUntilOver();

    delay(2000);

    requestLeaveGrid();
    runTestUntilOver();
}

void leaveGridToLeftNormalTest() {
    resetGridPosition(Position{{8, 7}, RobotOrientation::Y_NEGATIVE});

    requestPinDropPosition(GridCoord{3, 1});
    runTestUntilOver();

    delay(2000);

    requestLeaveGrid();
    runTestUntilOver();
}

void leaveGridToLeftBottomTest() {
    resetGridPosition(Position{{8, 7}, RobotOrientation::Y_NEGATIVE});

    requestPinDropPosition(GridCoord{3, 7});
    runTestUntilOver();

    delay(2000);

    requestLeaveGrid();
    runTestUntilOver();
}

void dropFromLeftToOppositeAndLeave() {
    resetGridPosition(Position{{-1, 7}, RobotOrientation::Y_NEGATIVE});

    requestPinDropPosition(GridCoord{7, 2});
    runTestUntilOver();

    delay(2000);

    requestLeaveGrid();
    runTestUntilOver();
}

void dropFromRightToOppositeAndLeave() {
    resetGridPosition(Position{{8, 7}, RobotOrientation::Y_NEGATIVE});

    requestPinDropPosition(GridCoord{0, 2});
    runTestUntilOver();

    delay(2000);

    requestLeaveGrid();
    runTestUntilOver();
}

void runGridNavTests() {
    // turnNeg90Test();
    // turnNeg180Test();
    turn90Test();

    // leaveGridToRightNormalTest();
    // leaveGridToRightBottomTest();

    // leaveGridToLeftNormalTest();
    // leaveGridToLeftBottomTest();

    // dropFromLeftToOppositeAndLeave();
    // dropFromRightToOppositeAndLeave();
}
