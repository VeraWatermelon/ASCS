#ifndef __GLOBAL_H
#define __GLOBAL_H

#include "pid.h" 
#include "stdint.h"

extern PID_Inc_t *t_pid;
extern PID_Inc_t *speed_right_pid;
extern PID_Inc_t *speed_left_pid;
extern int16_t speedori;
extern int16_t speed_l;
extern int16_t speed_r;
extern uint16_t otsu_threshold; 
extern int16_t encoder_data_1;
extern int16_t encoder_data_2;
extern float speed_left_pidout,speed_right_pidout;
extern int16_t speed_left_target,speed_right_target;


#endif