#include "PID_follow_line.h"
#include "sensors/line_follower.h"
#include <Arduino.h>
#include <LibRobus.h>

//_______________________________________________________________________________________________________________________________________
//_______________________________________________________________________________________________________________________________________

unsigned long Last_Time = 0;
float Past_Error = 0;
float KD_N = 1;
float KP_N = .1;
float KD_B = 2;
float KP_B = .1;

float Capteurs_Left;
float Capteurs_Middle;
float Capteurs_Right;

float base_speed = .25;
float ponderation = .4;
float Live_Error = 0;
float Deriv = 0;
bool First = true;
unsigned long Now = millis();

constexpr float maxOutput = 0.45;

void Follow_line(int ligne) {
    Capteurs Valeurs = Binary_Conversion();

    Capteurs_Left = Valeurs.C_Left;
    Capteurs_Middle = Valeurs.C_Middle;
    Capteurs_Right = Valeurs.C_Right;

    if (ligne == white) {

        Capteurs_Left = -Capteurs_Left;
        Capteurs_Middle = -Capteurs_Middle;
        Capteurs_Right = -Capteurs_Right;

        follow_line_calc(white);

    }

    else if (ligne == black) {

        follow_line_calc(black);
    }

    Last_Time = Now;
    First = false;
}

void Live_Error_Calc(int side) {

    if (side == RIGHT) {
        Live_Error = Capteurs_Right * ponderation + (1 - Capteurs_Middle);
    } else if (side == LEFT) {
        Live_Error = Capteurs_Left * ponderation + (1 - Capteurs_Middle);
    }
}

void Deriv_Calc_PID() {

    Now = millis();

    if ((Now - Last_Time != 0) && (Now - Last_Time < 250) && (First != true)) {
        Deriv = (Live_Error - Past_Error) / (Now - Last_Time);
    }
}

float Motor_Calc(int ton) {

    if (ton == white) {
        return (Live_Error * KP_B + Deriv * KD_B);
    } else if (ton == black) {
        return (Live_Error * KP_N + Deriv * KD_N);
    }

    return 0;
}

void follow_line_calc(int ton) {

    if (Capteurs_Left < -.8 && Capteurs_Right < -.8) {
        MOTOR_SetSpeed(RIGHT, base_speed);
        MOTOR_SetSpeed(LEFT, base_speed);
    }

    else if (Capteurs_Left < Capteurs_Right) {
        Live_Error_Calc(RIGHT);

        Deriv_Calc_PID();

        MOTOR_SetSpeed(LEFT, constrain(base_speed + Motor_Calc(ton), -maxOutput, maxOutput));
        MOTOR_SetSpeed(RIGHT, constrain(base_speed - Motor_Calc(ton), -maxOutput, maxOutput));
        Past_Error = Live_Error;
    }

    else if (Capteurs_Right < Capteurs_Left) {
        Live_Error_Calc(LEFT);

        Deriv_Calc_PID();

        MOTOR_SetSpeed(LEFT, constrain(base_speed - Motor_Calc(ton), -maxOutput, maxOutput));
        MOTOR_SetSpeed(RIGHT, constrain(base_speed + Motor_Calc(ton), -maxOutput, maxOutput));
        Past_Error = Live_Error;
    }

    else {
        MOTOR_SetSpeed(RIGHT, base_speed);
        MOTOR_SetSpeed(LEFT, base_speed);
    }
}