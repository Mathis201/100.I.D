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

void Follow_line(int Vitesse_P_N) {
    Capteurs Valeurs = Binary_Conversion();

    Capteurs_Left = Valeurs.C_Left;
    Capteurs_Middle = Valeurs.C_Middle;
    Capteurs_Right = Valeurs.C_Right;

    follow_line_calc(Vitesse_P_N);

    Last_Time = Now;
    First = false;
}

void Live_Error_Calc(int side) {

    if (side == RIGHT) {
        Live_Error = Capteurs_Right * ponderation + (1 - Capteurs_Middle);
    } 
    else if (side == LEFT) {
        Live_Error = Capteurs_Left * ponderation + (1 - Capteurs_Middle);
    }
}

void Deriv_Calc_PID() {

    Now = millis();

    if ((Now - Last_Time != 0) && (Now - Last_Time < 250) && (First != true)) {
        Deriv = (Live_Error - Past_Error) / (Now - Last_Time);
    }
}

float Motor_Calc() {

    return (Live_Error * KP_N + Deriv * KD_N);
}

void follow_line_calc(int Vitesse_P_N) {

    if (Capteurs_Left > .8 && Capteurs_Right > .8) {
        MOTOR_SetSpeed(RIGHT, base_speed);
        MOTOR_SetSpeed(LEFT, base_speed);
    }

    else if (Capteurs_Left < Capteurs_Right) {
        Live_Error_Calc(RIGHT);

        Deriv_Calc_PID();

        if (Vitesse_P_N == Avance)
        {
            MOTOR_SetSpeed(LEFT, constrain(base_speed + Motor_Calc(), -maxOutput, maxOutput));
            MOTOR_SetSpeed(RIGHT, constrain(base_speed - Motor_Calc(), -maxOutput, maxOutput));
        }
        else if (Vitesse_P_N == Recule)
        {
            MOTOR_SetSpeed(LEFT, constrain(-base_speed - Motor_Calc(), -maxOutput, maxOutput));
            MOTOR_SetSpeed(RIGHT, constrain(-base_speed + Motor_Calc(), -maxOutput, maxOutput));
        }
        
        Past_Error = Live_Error;
    }

    else if (Capteurs_Right < Capteurs_Left) {
        Live_Error_Calc(LEFT);

        Deriv_Calc_PID();
        if (Vitesse_P_N == Avance)
        {
            MOTOR_SetSpeed(LEFT, constrain(base_speed - Motor_Calc(), -maxOutput, maxOutput));
            MOTOR_SetSpeed(RIGHT, constrain(base_speed + Motor_Calc(), -maxOutput, maxOutput));
        }
        else if (Vitesse_P_N == Recule)
        {
            MOTOR_SetSpeed(LEFT, constrain(-base_speed + Motor_Calc(), -maxOutput, maxOutput));
            MOTOR_SetSpeed(RIGHT, constrain(-base_speed - Motor_Calc(), -maxOutput, maxOutput));
        }
        
        Past_Error = Live_Error;
    }

    else {
        MOTOR_SetSpeed(RIGHT, base_speed);
        MOTOR_SetSpeed(LEFT, base_speed);
    }
}