#ifndef __MOTOR_H
#define __MOTOR_H

#include "zf_common_headfile.h"

void speed_left(int16_t speed);
void speed_right(int16_t speed);
void motor_init();
uint8_t p(void);

#endif
