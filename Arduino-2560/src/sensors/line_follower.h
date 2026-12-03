#pragma once

struct Capteurs {
    float C_Left;
    float C_Middle;
    float C_Right;
};

enum ton {
    white,
    black,
    none
};

void initLineSensor();
Capteurs Binary_Conversion();

void updateLineFollower();

bool isLineDetectedLeft(ton lineColor);
bool isLineDetectedMiddle(ton lineColor);
bool isLineDetectedRight(ton lineColor);

int getNormalizedLineReading();
