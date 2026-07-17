#ifndef __ENCODER_H
#define __ENCODER_H


#define ENCODER_1                   (TIM3_ENCODER)
#define ENCODER_1_LSB               (TIM3_ENCODER_CH1_B4)
#define ENCODER_1_DIR               (TIM3_ENCODER_CH2_B5)

#define ENCODER_2                   (TIM4_ENCODER)
#define ENCODER_2_LSB               (TIM4_ENCODER_CH1_B6)
#define ENCODER_2_DIR               (TIM4_ENCODER_CH2_B7)


#include "zf_common_headfile.h"


void encoder_initLSB(void);

#endif