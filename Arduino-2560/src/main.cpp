/*
Projet: Le nom du script
Equipe: Votre numero d'equipe
Auteurs: Les membres auteurs du script
Description: Breve description du script
Date: Derniere date de modification
*/

/*
Inclure les librairies de functions que vous voulez utiliser
*/
#include <LibRobus.h>
<<<<<<< Updated upstream
=======
#include <MINI_MP3/audio.h>
#include <Position/PID_follow_line.h>
#include <Position/Position_Grille.h>
#include "motors/motor_management.h"

>>>>>>> Stashed changes

/*
Variables globales et defines
 -> defines...
 -> L'ensemble des fonctions y ont acces
*/

bool bumperArr;
int vertpin = 48;
int rougepin = 49;
bool vert = false;
bool rouge = false;
int etat = 0; // = 0 arrêt 1 = avance 2 = recule 3 = TourneDroit 4 = TourneGauche
int etatPast = 0;
float vitesse = 0.40;

/*
Vos propres fonctions sont creees ici
*/

void beep(int count) {
    for (int i = 0; i < count; i++) {
        AX_BuzzerON();
        delay(100);
        AX_BuzzerOFF();
        delay(100);
    }
    delay(400);
}

void arret() {
    MOTOR_SetSpeed(RIGHT, 0);
    MOTOR_SetSpeed(LEFT, 0);
};

void avance() {
    MOTOR_SetSpeed(RIGHT, vitesse);
    MOTOR_SetSpeed(LEFT, vitesse);
};

void recule() {
    MOTOR_SetSpeed(RIGHT, -0.5 * vitesse);
    MOTOR_SetSpeed(LEFT, -vitesse);
};

void tourneDroit() {
    MOTOR_SetSpeed(RIGHT, 0.5 * vitesse);
    MOTOR_SetSpeed(LEFT, -0.5 * vitesse);
};

void tourneGauche() {
    MOTOR_SetSpeed(RIGHT, -0.5 * vitesse);
    MOTOR_SetSpeed(LEFT, 0.5 * vitesse);
};

/*
Fonctions d'initialisation (setup)
 -> Se fait appeler au debut du programme
 -> Se fait appeler seulement un fois
 -> Generalement on y initilise les varibbles globales
*/
void setup() {
    BoardInit();

    // initialisation
    pinMode(vertpin, INPUT);
    pinMode(rougepin, INPUT);
    delay(100);
    beep(3);
}

<<<<<<< Updated upstream
/*
Fonctions de boucle infini
 -> Se fait appeler perpetuellement suite au "setup"
*/
void loop() {
    etatPast = etat;
    bumperArr = ROBUS_IsBumper(3);
    if (bumperArr) {
        if (etat == 0) {
            beep(2);
            etat = 1;
        } else {
            beep(1);
            etat = 0;
=======

int a=0;

void loop() {


if (ROBUS_IsBumper(RIGHT))
{
    Request_Reach_Position_XY(3,4);

    while (true)
    {

        // getNormalizedLineReading();   

        updateMotorInfo(millis());
        if (Update_Reach_Position_XY() && a == 0){

            Request_Reach_Position_XY(0,0);
            a++;
            delay(10000);
        }
        else if (Update_Reach_Position_XY() && a == 1){

            Request_Reach_Position_XY(1,6);
            a++;
            delay(10000);
        }
        else if (Update_Reach_Position_XY() && a == 2){

            Request_Reach_Position_XY(6,8);
>>>>>>> Stashed changes
        }
            
    }
    
}

<<<<<<< Updated upstream
    vert = digitalRead(vertpin);
    rouge = digitalRead(rougepin);
    if (etat > 0) {
        if (vert && rouge) { // aucun obstacle => avance
            etat = 1;
        }
        if (!vert && !rouge) { // obstacle devant => recule
            etat = 2;
        }
        if (!vert && rouge) { // obstacle à gauche => tourne droit
            etat = 3;
        }
        if (vert && !rouge) { // obstacle à droite => tourne gauche
            etat = 4;
        }
    }

    if (etatPast != etat) {
        arret();
        delay(50);
    } else {
        switch (etat) {
        case 0:
            arret();
            break;
        case 1:
            avance();
            break;
        case 2:
            recule();
            break;
        case 3:
            tourneDroit();
            break;
        case 4:
            tourneGauche();
            break;
        default:
            avance();
            etat = 1;
            break;
        }
    }
    delay(200);
=======




//     if (ROBUS_IsBumper(RIGHT)) {
//         while (true) {
//             Follow_line(white);
//         }
//     }

//     if (ROBUS_IsBumper(LEFT)) {
//         while (true) {
//             Follow_line(black);
//         }
//     }

//     if (ROBUS_IsBumper(REAR)) {
//         runBattleshipTests();
//     }

//     updateSerialManager();

//     switch (currentRobotState) {
//     case WAIT_FOR_NEXT_GAME: {
//         // wait for next game serial message
//         // bool isNewMessage;
//         // String stringRequestGame = getMessage(SerialMessageID::IS_NEW_GAME_REQUESTED, isNewMessage);
//         // if (isNewMessage) {
//         //     bool error;
//         //     auto gameRequested = stringToData<bool>(stringRequestGame, SerialMessageID::IS_NEW_GAME_REQUESTED, error);
//         //     if (!error) {
//         //         Serial.println(String(F("DEBUG received game request: ")) + (int)gameRequested);

//         //         if (gameRequested) {
//         //             switchRobotState(INITIAL_SETUP);
//         //         }
//         //     }
//         // }
//         break;
//     }

//     case INITIAL_SETUP: {
//         // resetGameManager();
//         // receivedGrid = false;
//         // receivedAlgorithmStrength = false;
//         // requestSendMessage("1", SerialMessageID::IS_RESET_REQUESTED); // ask ESP to reset bluetooth characteristics
//         // requestSendMessage("0", SerialMessageID::GAME_WINNER);

//         // markAllMessagesAsRead();
//         // switchRobotState(WAIT_FOR_GRID_AND_ALGORITHM);
//         break;
//     }

//     case WAIT_FOR_GRID_AND_ALGORITHM: {
//         // bool isNewMessage;
//         // if (!receivedAlgorithmStrength) {
//         //     String stringAlgorithm = getMessage(SerialMessageID::ALGORITHM_STRENGTH, isNewMessage);
//         //     if (isNewMessage) {
//         //         bool error;
//         //         AlgorithmStrength robotAlgorithmStrength = stringToData<AlgorithmStrength>(stringAlgorithm, SerialMessageID::ALGORITHM_STRENGTH, error);
//         //         if (!error) {
//         //             Serial.println(String(F("DEBUG updated algorithm strength to ")) + (int)robotAlgorithmStrength);
//         //             setRobotAlgorithmStrength(robotAlgorithmStrength);
//         //             receivedAlgorithmStrength = true;
//         //         }
//         //     }
//         // }

//         // if (!receivedGrid) {
//         //     String stringGrid = getMessage(SerialMessageID::PLAYER_GRID, isNewMessage);
//         //     if (isNewMessage) {
//         //         bool error;
//         //         auto playerGrid = stringToData<int (*)[kGridSize]>(stringGrid, SerialMessageID::PLAYER_GRID, error);
//         //         if (!error) {
//         //             Serial.println(String(F("DEBUG updated player grid")));
//         //             setPlayerCreatedGrid(playerGrid);
//         //             receivedGrid = true;
//         //         }
//         //     }
//         // }

//         // if (receivedGrid && receivedAlgorithmStrength) {
//         //     markAllMessagesAsRead();
//         //     switchRobotState(WAIT_FOR_PLAYER_SHOT);
//         // }

//         break;
//     }

//     case WAIT_FOR_PLAYER_SHOT: {
//         if (timerRunning) {
//             if (millis() > targetTime) {
//                 switchRobotState(RobotState::REGISTER_PLAYER_SHOT);
//             }
//         } else {
//             bool isNewMessage;
//             String stringPlayerShot = getMessage(SerialMessageID::PLAYER_LAST_SHOT_COORDS, isNewMessage);
//             if (isNewMessage) {
//                 bool error;
//                 auto playerShot = stringToData<Coord>(stringPlayerShot, SerialMessageID::PLAYER_LAST_SHOT_COORDS, error);
//                 if (!error) {
//                     // TODO: evaluate player shot, pick up colored pin from dropper
//                     // registerPlayerShot(playerShot);

//                     if (playerShot.y >= 0 && playerShot.y <= 2) {
//                         if (playerShot.y == 0) {
//                             testShotResult = ShotResult::MISS;
//                         } else if (playerShot.y == 1) {
//                             testShotResult = ShotResult::HIT;
//                         } else if (playerShot.y == 2) {
//                             testShotResult = ShotResult::SINK;
//                         }

//                         if (testShotResult == ShotResult::MISS) {
//                             sendPlateToPosition(PlatePosition::WHITE);
//                         } else {
//                             sendPlateToPosition(PlatePosition::RED);
//                         }

//                         targetTime = millis() + dropperMovementDelay;
//                         timerRunning = true;
//                     }
//                 }
//             }
//         }
//     }

//     case MOVE_TO_PLAYER_SHOT: {
//         // TODO: move from current position to player shot
//         break;
//     }

//     case REGISTER_PLAYER_SHOT: {
//         /* TODO:
//         drop pin from dropper,
//         play sound,
//         send shot result,
//         decide if game is over
//         */
//         if (timerRunning) {
//             if (millis() > targetTime) {
//                 switchRobotState(RobotState::WAIT_FOR_PLAYER_SHOT);
//             }
//         } else {
//             targetTime = millis() + dropperMovementDelay;
//             timerRunning = true;
//             sendPlateToPosition(MIDDLE);
//         }
//         break;
//     }

//     case MANAGE_ROBOT_SHOT: {
//         /* TODO:
//         generate robot shot coords,
//         evaluate shot,
//         send both info to player,
//         decide if game is over
//         */

//         // requestSendMessage("G2", SerialMessageID::ROBOT_LAST_SHOT_COORDS);
//         // requestSendMessage(String(static_cast<int>(ShotResult::SINK)), SerialMessageID::ROBOT_LAST_SHOT_RESULT);
//         // requestSendMessage("1", SerialMessageID::IS_NEW_GAME_REQUESTED);
//         break;
//     }

//     case GAME_OVER: {
//         // TODO: send game over message, play sound?
//         // requestSendMessage("1", SerialMessageID::GAME_WINNER);
//         break;
//     }

//     default:
//         break;
//     }
>>>>>>> Stashed changes
}
