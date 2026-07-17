#include "encoder.h"

int16 encoder_data_1 = 0;
int16 encoder_data_2 = 0;

void encoder_initLSB(void)
{
    encoder_dir_init(ENCODER_1, ENCODER_1_LSB, ENCODER_1_DIR); 
    encoder_dir_init(ENCODER_2, ENCODER_2_LSB, ENCODER_2_DIR); 
}
