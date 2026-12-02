#pragma once
#include <BLECharacteristicManager.h>
#include <BLEServer.h>

void setupGameInfoService(BLEServer *pServer,
                          BLECharacteristicManager<AlgorithmStrength> &algorithmStrengthCharacteristic,
                          BLECharacteristicManager<GameWinner> &isGameOverCharacteristic,
                          BLECharacteristicManager<bool> &isNewGameRequestedCharacteristic);