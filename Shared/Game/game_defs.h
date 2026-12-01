#pragma once
#include <stdint.h>

enum class AlgorithmStrength : uint8_t {
    RANDOM,
    NORMAL,
    PROF,
    _COUNT
};

enum class ShotResult : uint8_t {
    HIT,
    SINK,
    MISS,
    _COUNT
};

enum class GameWinner : uint8_t {
    NONE,
    PLAYER,
    ROBOT,
    _COUNT
};

struct Coord {
    int x;
    int y;
};

constexpr int kGridSize = 8;
inline const char *kValidRows = "ABCDEFGH";
inline const char *kValidColumns = "12345678";
constexpr int kNumberOfBoats = 5;
constexpr int kBoatLengths[kNumberOfBoats] = {2, 2, 3, 4, 5};