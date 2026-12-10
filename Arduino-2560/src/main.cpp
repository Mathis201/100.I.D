// ##5-0011000022000000003330004444000055555000000000000000000000000000
#include "Grille-Position/PID_follow_line.h"
#include "game/game_manager.h"
#include "game_defs.h"
#include "grid/grid_navigation.h"
#include "motors/motor_management.h"
#include "motors/servo_management.h"
#include "sensors/line_follower.h"
#include "serial_manager.h"
#include "string_data_helper.h"
#include "tests/grid_nav_tests.h"
#include <LibRobus.h>
#include <MINI_MP3/audio.h>

enum RobotState {
    INITIAL_SETUP,
    WAIT_FOR_GRID_AND_ALGORITHM,
    WAIT_FOR_PLAYER_SHOT,
    MOVE_TO_PLAYER_SHOT,
    REGISTER_PLAYER_SHOT,
    MANAGE_ROBOT_SHOT,
    GAME_OVER,
    WAIT_FOR_NEXT_GAME,
};

constexpr int dropperMovementDelay = 1500;
constexpr int puckGateMovementDelay = 1000;
constexpr int kDelayAfterDrop = 1500;

// TODO: validate robot start position
constexpr Position robotStartPosition = Position{GridCoord{8, 7}, RobotOrientation::Y_NEGATIVE};

RobotState currentRobotState;

bool receivedGrid;
bool receivedAlgorithmStrength;

unsigned long targetTime = 0;
bool timerRunning = false;
bool gateOpened = false;
bool pinLoaded = false;
bool isSoundCommandReceived = true;

GridCoord currentPlayerShot;
ShotResult currentPlayerShotResult;

void switchRobotState(RobotState newState) {
    markAllMessagesAsRead();
    timerRunning = false;
    Serial.println(String("DEBUG switched state to ") + (int)newState);
    currentRobotState = newState;
}

void setup() {
    BoardInit();
    Serial1.begin(9600);
    srand(analogRead(A0));

    audio_init(25);
    initLineSensor();
    initServo();
    initSerialManager(Serial1);

    requestSendMessage("1", SerialMessageID::IS_RESET_REQUESTED); // ask ESP to reset bluetooth characteristics

    switchRobotState(WAIT_FOR_NEXT_GAME);

    resetGridPosition(robotStartPosition);
}

void loop() {
    // wait for next game serial message
    bool isNewMessage;
    String stringRequestGame = getMessage(SerialMessageID::IS_NEW_GAME_REQUESTED, isNewMessage);
    if (isNewMessage) {
        bool error;
        auto gameRequested = stringToData<bool>(stringRequestGame, SerialMessageID::IS_NEW_GAME_REQUESTED, error);
        if (!error) {
            Serial.println(String(F("DEBUG received game request: ")) + (int)gameRequested);

            if (gameRequested && !(currentRobotState == INITIAL_SETUP || currentRobotState == WAIT_FOR_GRID_AND_ALGORITHM)) {
                switchRobotState(INITIAL_SETUP);
            }
        }
    }

    // if (ROBUS_IsBumper(LEFT)) {
    //     while (true) {
    //         Follow_line(white);
    //     }
    // }

    // if (ROBUS_IsBumper(RIGHT)) {
    //     testPuckDrop(RED);
    // }

    // if (ROBUS_IsBumper(REAR)) {
    //     runGridNavTests();
    // }

    // if (ROBUS_IsBumper(REAR)) {
    //     testDropPuckSequence();
    // }

    // if (ROBUS_IsBumper(REAR)) {
    //     while (true) {
    //         Follow_line();
    //     }
    // }

    if (ROBUS_IsBumper(REAR)) {
        if (!isSoundCommandReceived) {
            audio_jouer(Son::RESET);
            resetGridPosition(robotStartPosition);
        }
        isSoundCommandReceived = true;
    } else {
        isSoundCommandReceived = false;
    }

    updateSerialManager();
    audio_update();
    updateMotorInfo(millis());
    updateLineFollower();
    // getNormalizedLineReading();

    switch (currentRobotState) {
    case INITIAL_SETUP: {
        if (!isGridMovementFinished()) {
            updateGridNavigation();
        } else {
            audio_jouer(Son::START);

            resetGameManager();
            receivedGrid = false;
            receivedAlgorithmStrength = false;
            gateOpened = false;
            pinLoaded = false;
            timerRunning = false;
            requestSendMessage("1", SerialMessageID::IS_RESET_REQUESTED); // ask ESP to reset bluetooth characteristics

            switchRobotState(WAIT_FOR_GRID_AND_ALGORITHM);
        }

        break;
    }

    case WAIT_FOR_GRID_AND_ALGORITHM: {
        bool isNewMessage;
        if (!receivedAlgorithmStrength) {
            String stringAlgorithm = getMessage(SerialMessageID::ALGORITHM_STRENGTH, isNewMessage);
            if (isNewMessage) {
                bool error;
                AlgorithmStrength robotAlgorithmStrength = stringToData<AlgorithmStrength>(stringAlgorithm, SerialMessageID::ALGORITHM_STRENGTH, error);
                if (!error) {
                    Serial.println(String(F("DEBUG updated algorithm strength to ")) + (int)robotAlgorithmStrength);
                    setRobotAlgorithmStrength(robotAlgorithmStrength);
                    receivedAlgorithmStrength = true;
                }
            }
        }

        if (!receivedGrid) {
            String stringGrid = getMessage(SerialMessageID::PLAYER_GRID, isNewMessage);
            if (isNewMessage) {
                bool error;
                auto playerGrid = stringToData<int (*)[kGridSize]>(stringGrid, SerialMessageID::PLAYER_GRID, error);
                if (!error) {
                    Serial.println(String(F("DEBUG updated player grid")));
                    setPlayerCreatedGrid(playerGrid);
                    receivedGrid = true;
                    debugPrintGrid(playerGrid);
                }
            }
        }

        if (receivedGrid && receivedAlgorithmStrength) {
            debugPrintRobotGrid();
            switchRobotState(WAIT_FOR_PLAYER_SHOT);
        }

        break;
    }

    case WAIT_FOR_PLAYER_SHOT: {

        if (!isGridMovementFinished()) {
            updateGridNavigation();
            break;
        }

        if (timerRunning) {
            if (millis() > targetTime) {
                switchRobotState(MOVE_TO_PLAYER_SHOT);
            }
        } else {
            bool isNewMessage;

            String stringPlayerShot = getMessage(SerialMessageID::PLAYER_LAST_SHOT_COORDS, isNewMessage);

            if (isNewMessage) {
                bool error;

                auto playerShot = stringToData<GridCoord>(stringPlayerShot, SerialMessageID::PLAYER_LAST_SHOT_COORDS, error);

                if (!error) {

                    currentPlayerShot = playerShot;

                    registerPlayerShot(currentPlayerShot);
                    currentPlayerShotResult = getLastPlayerShotResult();

                    if (currentPlayerShotResult == ShotResult::MISS) {
                        sendPlateToPosition(PlatePosition::WHITE);
                    } else {
                        sendPlateToPosition(PlatePosition::RED);
                    }

                    requestPinDropPosition(currentPlayerShot);

                    pinLoaded = false;
                    targetTime = millis() + dropperMovementDelay;

                    switchRobotState(MOVE_TO_PLAYER_SHOT);
                    timerRunning = true;
                }
            }
        }
        break;
    }

    case MOVE_TO_PLAYER_SHOT: {
        updateGridNavigation();

        if (timerRunning && millis() >= targetTime) {
            sendPlateToPosition(PlatePosition::MIDDLE);
            timerRunning = false;
        }

        if (!pinLoaded && millis() >= targetTime) {
            pinLoaded = true;
        }

        if (isGridMovementFinished() && pinLoaded) {

            switchRobotState(REGISTER_PLAYER_SHOT);

            targetTime = millis() + puckGateMovementDelay;
            timerRunning = true;
            gateOpened = false;
        }
        break;
    }

    case REGISTER_PLAYER_SHOT: {
        if (timerRunning) {
            if (millis() >= targetTime) {

                if (!gateOpened) {
                    sendGateToPosition(GatePosition::OPEN);
                    gateOpened = true;
                    targetTime = millis() + puckGateMovementDelay;

                    switch (currentPlayerShotResult) {
                    case ShotResult::MISS:
                        audio_jouer(RATE);
                        break;

                    case ShotResult::HIT:
                        audio_jouer(TOUCHE);
                        break;

                    case ShotResult::SINK:
                        audio_jouer(COULE);
                        break;

                    default:
                        break;
                    }
                }

                else {
                    sendGateToPosition(GatePosition::CLOSE);
                    gateOpened = false;

                    requestSendMessage(dataToString(currentPlayerShotResult, SerialMessageID::PLAYER_LAST_SHOT_RESULT), SerialMessageID::PLAYER_LAST_SHOT_RESULT);

                    GameWinner winner = getGameWinner();

                    if (winner != GameWinner::NONE) {
                        if (winner == GameWinner::PLAYER) {
                            audio_jouer(Son::WIN);
                        } else {
                            audio_jouer(Son::LOSE);
                        }
                        requestSendMessage(dataToString(winner, SerialMessageID::GAME_WINNER), SerialMessageID::GAME_WINNER);
                        // garbage data to trigger notifications on app
                        requestSendMessage(dataToString(GridCoord{0, 0}, SerialMessageID::ROBOT_LAST_SHOT_COORDS), SerialMessageID::ROBOT_LAST_SHOT_COORDS);
                        requestSendMessage(dataToString(ShotResult::MISS, SerialMessageID::ROBOT_LAST_SHOT_RESULT), SerialMessageID::ROBOT_LAST_SHOT_RESULT);

                        requestLeaveGrid();
                        switchRobotState(GAME_OVER);
                    } else {
                        timerRunning = false;
                        switchRobotState(MANAGE_ROBOT_SHOT);
                    }
                }
            }
        }

        break;
    }

    case MANAGE_ROBOT_SHOT: {
        if (timerRunning && millis() >= targetTime) {
            requestLeaveGrid();
            switchRobotState(WAIT_FOR_PLAYER_SHOT);
        } else if (!timerRunning) {
            GridCoord robotShot = getNextRobotShot();
            ShotResult result = registerRobotShot(robotShot);

            requestSendMessage(dataToString(robotShot, SerialMessageID::ROBOT_LAST_SHOT_COORDS), SerialMessageID::ROBOT_LAST_SHOT_COORDS);
            requestSendMessage(dataToString(result, SerialMessageID::ROBOT_LAST_SHOT_RESULT), SerialMessageID::ROBOT_LAST_SHOT_RESULT);

            GameWinner winner = getGameWinner();

            // need to send game winner whether robot wins or not
            requestSendMessage(dataToString(winner, SerialMessageID::GAME_WINNER), SerialMessageID::GAME_WINNER);

            if (winner != GameWinner::NONE) {
                if (winner == GameWinner::PLAYER) {
                    audio_jouer(Son::WIN);
                } else {
                    audio_jouer(Son::LOSE);
                }
                switchRobotState(GAME_OVER);
            } else {
                targetTime = millis() + kDelayAfterDrop;
                timerRunning = true;
            }
        }

        break;
    }

    case GAME_OVER: {
        if (!isGridMovementFinished()) {
            updateGridNavigation();
        } else {
            switchRobotState(WAIT_FOR_NEXT_GAME);
        }
        break;
    }

    case WAIT_FOR_NEXT_GAME: {
        break;
    }

    default:
        break;
    }

    delay(5);
}
