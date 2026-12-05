#pragma once
#include "algorithme_battleship.h"
#include "game_defs.h"

void resetGameManager();

void setRobotAlgorithmStrength(AlgorithmStrength chosenStrength);

void setPlayerCreatedGrid(int newPlayerGrid[kGridSize][kGridSize]);

ShotResult registerRobotShot(GridCoord robotShot);

void registerPlayerShot(GridCoord playerShot);
ShotResult getLastPlayerShotResult();

GridCoord getNextRobotShot();

GameWinner getGameWinner();

void debugPrintRobotGrid();

void debugPrintGrid(int grid[kGridSize][kGridSize]);