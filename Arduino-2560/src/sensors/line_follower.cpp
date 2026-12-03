#include "line_follower.h"
#include "LibRobus.h"

#define LINE_SENSOR_LEFT_PIN A7
#define LINE_SENSOR_MIDDLE_PIN A6
#define LINE_SENSOR_RIGHT_PIN A5

// constexpr static float Blanc_Left = 420;
constexpr static float Bleu_Left = 50;
constexpr static float Noir_Left = 400;

// constexpr static float Blanc_Middle = 460;
constexpr static float Bleu_Middle = 100;
constexpr static float Noir_Middle = 750;

// constexpr static float Blanc_Right = 400;
constexpr static float Bleu_Right = 50;
constexpr static float Noir_Right = 350;

constexpr static float kBlackDetectedThreshold = 0.5;

// constexpr static float kWhiteDetectedThreshold = -0.75;

constexpr static int kSuccessiveValuesNeeded = 4;

static ton debouncedTonLeft = ton::none;
static int lastLeftSeen = ton::none;
static int currentLeftSeenCount = 0;

static ton debouncedTonMiddle = ton::none;
static int lastMiddleSeen = ton::none;
static int currentMiddleSeenCount = 0;

static ton debouncedTonRight = ton::none;
static int lastRightSeen = ton::none;
static int currentRightSeenCount = 0;

void initLineSensor() {
    pinMode(LINE_SENSOR_LEFT_PIN, INPUT);
    pinMode(LINE_SENSOR_MIDDLE_PIN, INPUT);
    pinMode(LINE_SENSOR_RIGHT_PIN, INPUT);
}

Capteurs Binary_Conversion() {
    Capteurs Valeurs;

    float V_Left = analogRead(LINE_SENSOR_LEFT_PIN);
    float V_Middle = analogRead(LINE_SENSOR_MIDDLE_PIN);
    float V_Right = analogRead(LINE_SENSOR_RIGHT_PIN);

    float Left;
    float Middle;
    float Right;

    int Dif_Left = V_Left - Bleu_Left;
    int Dif_Middle = V_Middle - Bleu_Middle;
    int Dif_Right = V_Right - Bleu_Right;

    // if (V_Left <= Bleu_Left) {
    //     Left = constrain((Dif_Left) / (Bleu_Left - Blanc_Left), -1, 1);
    // } else if (V_Left > Bleu_Left) {
    Left = constrain((Dif_Left) / (Noir_Left - Bleu_Left), 0, 1);
    // }

    // if (V_Middle <= Bleu_Middle) {
    // Middle = constrain((Dif_Middle) / (Bleu_Middle - Blanc_Middle), -1, 1);
    // } else if (V_Middle > Bleu_Middle) {
    Middle = constrain((Dif_Middle) / (Noir_Middle - Bleu_Middle), 0, 1);
    // }

    // if (V_Right <= Bleu_Right) {
    // Right = constrain((Dif_Right) / (Bleu_Right - Blanc_Right), -1, 1);
    // } else if (V_Right > Bleu_Right) {
    Right = constrain((Dif_Right) / (Noir_Right - Bleu_Right), 0, 1);
    // }

    Valeurs.C_Left = Left;
    Valeurs.C_Middle = Middle;
    Valeurs.C_Right = Right;

    return Valeurs;
}

ton getTonSeen(float percentage) {
    if (percentage >= kBlackDetectedThreshold) {
        return ton::black;
    }
    // if (percentage <= kWhiteDetectedThreshold) {
    //     return ton::white;
    // }

    return ton::none;
}

void updateLineFollower() {
    Capteurs values = Binary_Conversion();

    ton newLeft = getTonSeen(values.C_Left);
    if (newLeft == lastLeftSeen) {
        currentLeftSeenCount += 1;
        if (currentLeftSeenCount >= kSuccessiveValuesNeeded) {
            debouncedTonLeft = newLeft;
        }
    } else {
        currentLeftSeenCount = 0;
    }
    lastLeftSeen = newLeft;

    ton newMiddle = getTonSeen(values.C_Middle);
    if (newMiddle == lastMiddleSeen) {
        currentMiddleSeenCount += 1;
        if (currentMiddleSeenCount >= kSuccessiveValuesNeeded) {
            debouncedTonMiddle = newMiddle;
        }
    } else {
        currentMiddleSeenCount = 0;
    }
    lastMiddleSeen = newMiddle;

    ton newRight = getTonSeen(values.C_Right);
    if (newRight == lastRightSeen) {
        currentRightSeenCount += 1;
        if (currentRightSeenCount >= kSuccessiveValuesNeeded) {
            debouncedTonRight = newRight;
        }
    } else {
        currentRightSeenCount = 0;
    }
    lastRightSeen = newRight;

    // Serial.print("Left: ");
    // Serial.print(debouncedTonLeft);
    // Serial.print(" ");
    // Serial.print(values.C_Left);
    // Serial.print(", Middle: ");
    // Serial.print(debouncedTonMiddle);
    // Serial.print(" ");
    // Serial.print(values.C_Middle);
    // Serial.print(", Right: ");
    // Serial.print(debouncedTonRight);
    // Serial.print(" ");
    // Serial.println(values.C_Right);
}

bool isLineDetectedLeft(ton lineColor) {
    return debouncedTonLeft == lineColor;
}

bool isLineDetectedMiddle(ton lineColor) {
    return debouncedTonMiddle == lineColor;
}

bool isLineDetectedRight(ton lineColor) {
    return debouncedTonRight == lineColor;
}

int getNormalizedLineReading() {
    Serial.print("Left: ");
    Serial.print(analogRead(LINE_SENSOR_LEFT_PIN));
    Serial.print(", Middle: ");
    Serial.print(analogRead(LINE_SENSOR_MIDDLE_PIN));
    Serial.print(", Right: ");
    Serial.println(analogRead(LINE_SENSOR_RIGHT_PIN));

    float valeurGauche = analogRead(LINE_SENSOR_LEFT_PIN);
    float valeurMilieu = analogRead(LINE_SENSOR_MIDDLE_PIN);
    float valeurDroite = analogRead(LINE_SENSOR_RIGHT_PIN);

    static unsigned long SommeGauche = 0;
    static unsigned long SommeMilieu = 0;
    static unsigned long SommeDroite = 0;
    static int nombreFois = 0;
    static int MaxGauche = 0;
    static int MaxMilieu = 0;
    static int MaxDroite = 0;
    static int MinGauche = valeurGauche;
    static int MinMilieu = valeurMilieu;
    static int MinDroite = valeurDroite;

    SommeGauche += valeurGauche;
    SommeMilieu += valeurMilieu;
    SommeDroite += valeurDroite;
    nombreFois++;

    if (valeurGauche > MaxGauche) {
        MaxGauche = valeurGauche;
    }

    if (valeurMilieu > MaxMilieu) {
        MaxMilieu = valeurMilieu;
    }
    if (valeurDroite > MaxDroite) {
        MaxDroite = valeurDroite;
    }
    if (valeurGauche < MinGauche) {
        MinGauche = valeurGauche;
    }
    if (valeurMilieu < MinMilieu) {
        MinMilieu = valeurMilieu;
    }

    if (valeurDroite < MinDroite) {
        MinDroite = valeurDroite;
    }
    if (ROBUS_IsBumper(LEFT)) {
        Serial.print("Valeur max Gauche est : ");
        Serial.println(MaxGauche);
        Serial.print("Valeur max Milieu est : ");
        Serial.println(MaxMilieu);
        Serial.print("Valeur max Droite est : ");
        Serial.println(MaxDroite);
        Serial.print("Valeur min Gauche est: ");
        Serial.println(MinGauche);
        Serial.print("Valeur min Milieu est: ");
        Serial.println(MinMilieu);
        Serial.print("Valeur min Droit est: ");
        Serial.println(MinDroite);
        unsigned long MoyenneGauche = (SommeGauche) / nombreFois;
        unsigned long MoyenneMilieu = (SommeMilieu) / nombreFois;
        unsigned long MoyenneDroite = (SommeDroite) / nombreFois;

        Serial.print("Moyenne Gauche:");
        Serial.println(MoyenneGauche);
        Serial.print("Moyenne Milieu:");
        Serial.println(MoyenneMilieu);
        Serial.print("Moyenne Droite:");
        Serial.println(MoyenneDroite);
    }

    return 0;
}