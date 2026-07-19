#ifndef __GLOBAL_H
#define __GLOBAL_H

#include "pid.h" 
#include "stdint.h"

extern PID_Inc_t *t_pid;
extern int16_t speedori;
extern uint16_t otsu_threshold; 
extern int16_t encoder_data_1;
extern int16_t encoder_data_2;

#endif