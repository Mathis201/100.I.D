#include "game_manager.h"
#include "algorithme_battleship.h"
#include "game_defs.h"
#include "placer_bateau_aleatoirement.h"
#include <Arduino.h>

static AlgorithmStrength robotAlgorithmStrength;
static EtatOrdi robotAlgorithmState;

static int playerCreatedGrid[kGridSize][kGridSize] = {};
static int playerAttacksGrid[kGridSize][kGridSize] = {};

static int robotGeneratedGrid[kGridSize][kGridSize] = {};
static int robotAttacksGrid[kGridSize][kGridSize] = {};

static int playerShipsSunk = 0;
static int robotShipsSunk = 0;

static ShotResult lastPlayerShotResult;

void zeroOutGrid(int grid[kGridSize][kGridSize]) {
    for (int i = 0; i < kGridSize; i++) {
        for (int j = 0; j < kGridSize; j++) {
            grid[i][j] = 0;
        }
    }
}

void resetGameManager() {
    robotAlgorithmStrength = AlgorithmStrength::NORMAL;
    robotAlgorithmState = EtatOrdi();
    lastPlayerShotResult = ShotResult::MISS;
    playerShipsSunk = 0;
    robotShipsSunk = 0;

    zeroOutGrid(playerAttacksGrid);
    zeroOutGrid(robotAttacksGrid);
    zeroOutGrid(playerCreatedGrid);
    placer_bateau(robotGeneratedGrid, kBoatLengths, kNumberOfBoats);

    initialiser_ordi(robotAlgorithmState);
}

void setRobotAlgorithmStrength(AlgorithmStrength chosenStrength) {
    robotAlgorithmStrength = chosenStrength;
}

void setPlayerCreatedGrid(int newPlayerGrid[kGridSize][kGridSize]) {
    for (int i = 0; i < kGridSize; i++) {
        for (int j = 0; j < kGridSize; j++) {
            playerCreatedGrid[i][j] = newPlayerGrid[i][j];
        }
    }
}

GridCoord getNextRobotShot() {
    return effectuer_prochain_coup(robotAttacksGrid, playerCreatedGrid, robotAlgorithmState, robotAlgorithmStrength);
}

ShotResult registerRobotShot(GridCoord robotShot) {
    ShotResult resultat = evaluer_coup(robotShot, playerCreatedGrid, robotAttacksGrid);

    if (resultat == ShotResult::SINK) {
        robotShipsSunk++;
    }

    mettre_a_jour_stats_ordi(robotShot, resultat, robotAttacksGrid, robotAlgorithmState);

    return resultat;
}

void registerPlayerShot(GridCoord playerShot) {
    lastPlayerShotResult = evaluer_coup(playerShot, robotGeneratedGrid, playerAttacksGrid);

    if (lastPlayerShotResult == ShotResult::SINK) {
        playerShipsSunk++;
    }
}

ShotResult getLastPlayerShotResult() {
    return lastPlayerShotResult;
}

GameWinner getGameWinner() {
    if (playerShipsSunk >= kNumberOfBoats) {
        return GameWinner::PLAYER;
    }

    if (robotShipsSunk >= kNumberOfBoats) {
        return GameWinner::ROBOT;
    }

    return GameWinner::NONE;
}

void debugPrintRobotGrid() {
    Serial.println("Grille du robot:");

    for (int y = 0; y < kGridSize; y++) {
        for (int x = 0; x < kGridSize; x++) {
            Serial.print(robotGeneratedGrid[y][x]);
            Serial.print(" ");
        }
        Serial.println();
    }
}

void debugPrintGrid(int grid[kGridSize][kGridSize]) {
    Serial.println("Grille du joueur:");

    for (int y = 0; y < kGridSize; y++) {
        for (int x = 0; x < kGridSize; x++) {
            Serial.print(grid[y][x]);
            Serial.print(" ");
        }
        Serial.println();
    }
}