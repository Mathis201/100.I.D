#pragma once
#include "algorithme_battleship.h"
#include "game_defs.h"

void resetGameManager();

void setRobotAlgorithmStrength(AlgorithmStrength chosenStrength);

void setPlayerCreatedGrid(int newPlayerGrid[kGridSize][kGridSize]);

ShotResult registerRobotShot(Coord robotShot);

void registerPlayerShot(Coord playerShot);
ShotResult getLastPlayerShotResult();

Coord getNextRobotShot();

GameWinner getGameWinner();

void debugPrintRobotGrid();