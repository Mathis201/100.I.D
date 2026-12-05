
#ifndef PID_follow_line_H_
#define PID_follow_line_H_

void Follow_line();

void Live_Error_Calc(int side);

float motor_calc();

void Deriv_Calc_PID();

void follow_line_calc();


#endif