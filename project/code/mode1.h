#ifndef __MODE1_H
#define __MODE1_H

#include "global.h"
#include "stdint.h"
#include "Key.h"
#include "imad.h"
#include "pid.h"
#include "motor.h"

uint8_t mode1(void);
int16_t FloatToInt_Round(float val);

#endif