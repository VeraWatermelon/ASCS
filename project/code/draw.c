#include "draw.h"



void draw_left_right_edge(uint8_t gray_img[MT9V03X_H][MT9V03X_W])
{

    int start_row = MT9V03X_H - 1;
    int end_row = MT9V03X_H - search_top_line;
    if (end_row < 0) end_row = 0;

    for (int row = start_row; row >= end_row; row--) {

        int left_col = left_edge[row];
        if (left_col >= 0 && left_col < MT9V03X_W) {
            gray_img[row][left_col] = 0;
            if (left_col + 1 < MT9V03X_W) gray_img[row][left_col + 1] = 0;
            if (left_col - 1 >= 0) gray_img[row][left_col - 1] = 0;
        }


        int right_col = right_edge[row];
        if (right_col >= 0 && right_col < MT9V03X_W) {
            gray_img[row][right_col] = 0;
            if (right_col + 1 < MT9V03X_W) gray_img[row][right_col + 1] = 0;
            if (right_col - 1 >= 0) gray_img[row][right_col - 1] = 0;
        }
    }
}


void draw_mid_line(uint8_t gray_img[MT9V03X_H][MT9V03X_W])
{
    int start_row = MT9V03X_H - 1;
    int end_row = MT9V03X_H - search_top_line;
    if (end_row < 0) end_row = 0;

    for (int row = start_row; row >= end_row; row--) {
        int mid_col = mid_line[row];
        if (mid_col >= 0 && mid_col < MT9V03X_W) {
            gray_img[row][mid_col] = 0;
            if (mid_col + 1 < MT9V03X_W) gray_img[row][mid_col + 1] = 0;
            if (mid_col - 1 >= 0) gray_img[row][mid_col - 1] = 0;
        }
    }
}


void draw_all_lines(uint8_t gray_img[MT9V03X_H][MT9V03X_W])
{
    draw_left_right_edge(gray_img);
    draw_mid_line(gray_img);
}



void draw_anchors(uint8_t img[MT9V03X_H][MT9V03X_W])
{
    int bottom_row = MT9V03X_H - 1;
    int end_row = MT9V03X_H - search_top_line;
    if (end_row < 0) end_row = 0;
    
    // ============================================================
    // 1. 绘制底部左右边界锚点（用灰色 128，画粗一点）
    // ============================================================
    int left_bottom = left_edge[bottom_row];
    int right_bottom = right_edge[bottom_row];
    
    // 底部左边界锚点：画 3x3 方块
    if (left_bottom >= 0 && left_bottom < MT9V03X_W) {
        for (int dr = -1; dr <= 1; dr++) {
            for (int dc = -2; dc <= 2; dc++) {
                int r = bottom_row + dr;
                int c = left_bottom + dc;
                if (r >= 0 && r < MT9V03X_H && c >= 0 && c < MT9V03X_W) {
                    img[r][c] = 128;  // 灰色
                }
            }
        }
    }
    
    // 底部右边界锚点：画 3x3 方块
    if (right_bottom >= 0 && right_bottom < MT9V03X_W) {
        for (int dr = -1; dr <= 1; dr++) {
            for (int dc = -2; dc <= 2; dc++) {
                int r = bottom_row + dr;
                int c = right_bottom + dc;
                if (r >= 0 && r < MT9V03X_H && c >= 0 && c < MT9V03X_W) {
                    img[r][c] = 128;  // 灰色
                }
            }
        }
    }
    
    // ============================================================
    // 2. 绘制左最长白列锚点（画一整条竖线，灰色）
    // ============================================================
    if (left_anchor_col >= 0 && left_anchor_col < MT9V03X_W) {
        for (int row = bottom_row; row >= end_row; row--) {
            // 画粗一点（3列）
            for (int dc = -1; dc <= 1; dc++) {
                int c = left_anchor_col + dc;
                if (c >= 0 && c < MT9V03X_W) {
                    img[row][c] = 128;  // 灰色
                }
            }
        }
        // 在底部和顶部画加粗标记
        for (int dc = -2; dc <= 2; dc++) {
            int c = left_anchor_col + dc;
            if (c >= 0 && c < MT9V03X_W) {
                img[bottom_row][c] = 128;
                img[end_row][c] = 128;
            }
        }
    }
    
    // ============================================================
    // 3. 绘制右最长白列锚点（画一整条竖线，灰色）
    // ============================================================
    if (right_anchor_col >= 0 && right_anchor_col < MT9V03X_W) {
        for (int row = bottom_row; row >= end_row; row--) {
            // 画粗一点（3列）
            for (int dc = -1; dc <= 1; dc++) {
                int c = right_anchor_col + dc;
                if (c >= 0 && c < MT9V03X_W) {
                    img[row][c] = 128;  // 灰色
                }
            }
        }
        // 在底部和顶部画加粗标记
        for (int dc = -2; dc <= 2; dc++) {
            int c = right_anchor_col + dc;
            if (c >= 0 && c < MT9V03X_W) {
                img[bottom_row][c] = 128;
                img[end_row][c] = 128;
            }
        }
    }
}