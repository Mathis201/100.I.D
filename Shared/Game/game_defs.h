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

struct GridCoord {
    int x;
    int y;
};

enum class RobotOrientation {
    NONE,
    Y_POSITIVE,
    X_NEGATIVE,
    Y_NEGATIVE,
    X_POSITIVE,
};

struct Position {
    GridCoord coordinates;
    RobotOrientation orientation;
};

constexpr int kGridSize = 8;
inline const char *kValidRows = "ABCDEFGH";
inline const char *kValidColumns = "12345678";
constexpr int kNumberOfBoats = 5;
constexpr int kBoatLengths[kNumberOfBoats] = {2, 2, 3, 4, 5};