
#ifndef PID_follow_line_H_
#define PID_follow_line_H_

void Follow_line(int ton);

void Live_Error_Calc(int side);

float motor_calc(int ton);

void Deriv_Calc_PID();

void follow_line_calc(int ton);

#endif