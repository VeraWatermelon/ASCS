#ifndef DRAW_H
#define DRAW_H

#include "zf_common_headfile.h"
#include "imad.h"  

void draw_left_right_edge(uint8_t gray_img[MT9V03X_H][MT9V03X_W]);


void draw_mid_line(uint8_t gray_img[MT9V03X_H][MT9V03X_W]);


void draw_all_lines(uint8_t gray_img[MT9V03X_H][MT9V03X_W]);

void draw_anchors(uint8_t img[MT9V03X_H][MT9V03X_W]);
void draw_dual_longest_white_columns(uint8_t img[MT9V03X_H][MT9V03X_W]);

#endif