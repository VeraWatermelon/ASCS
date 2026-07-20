#include "imad.h"
#include <math.h>

// ===== 全局变量定义 =====
uint8_t binary_img[MT9V03X_H][MT9V03X_W]; //二值化图像

int16_t left_edge[MT9V03X_H]; //左边界
int16_t right_edge[MT9V03X_H]; //右边界
int16_t mid_line[MT9V03X_H];    //中线
int longest_white_col=0;			//最长白列

uint8_t search_top_line = 0;    //顶部截止
int16_t left_anchor_col = 0;    //左侧最长
int16_t right_anchor_col = 0;   //右侧最长
uint8_t left_lost[MT9V03X_H];
uint8_t right_lost[MT9V03X_H];


static int16_t last_bottom_mid = MT9V03X_W / 2;//上一帧底部中线
static uint32_t frame_counter = 0;  // 帧计数
uint16_t otsu_threshold = 128; // 阈值

// ===== 大津法历史阈值追踪（新增） =====
uint8_t threshold_flag = 0;  // 0: 固定阈值  1: 大津法

#define OTSU_SEARCH_RANGE 25    // 搜索半径，可调 15~30
static uint8_t last_best_threshold = 128;  // 上一帧的最佳阈值
static uint8_t is_first_frame = 1;         // 是否第一帧


//  大津法（优化版：降采样 + 整数运算 + 局部搜索）
static uint16_t otsu_get_threshold(uint8_t *gray_ptr, uint16_t width, uint16_t height)
{
    #define GRAY_LEVELS 256
    uint32_t pixel_count[GRAY_LEVELS] = {0};
    uint32_t total_pixels = 0;
    uint64_t gray_sum = 0;

    // ===== 优化1：降采样，i+=2, j+=2，只取 1/4 像素 =====
    for (uint16_t row = 0; row < height; row += 2) {
        for (uint16_t col = 0; col < width; col += 2) {
            uint8_t val = gray_ptr[row * width + col];
            pixel_count[val]++;
            gray_sum += val;
            total_pixels++;
        }
    }

    // ===== 优化3：确定搜索范围（历史阈值追踪） =====
    int start_t, end_t;
    
    if (is_first_frame) {
        // 第一帧：全范围搜索
        start_t = 0;
        end_t = GRAY_LEVELS - 1;
        is_first_frame = 0;
    } else {
        // 后续帧：在上一帧阈值附近搜索
        start_t = (last_best_threshold > OTSU_SEARCH_RANGE) ? 
                  last_best_threshold - OTSU_SEARCH_RANGE : 0;
        end_t = (last_best_threshold + OTSU_SEARCH_RANGE < GRAY_LEVELS) ? 
                last_best_threshold + OTSU_SEARCH_RANGE : GRAY_LEVELS - 1;
    }

    // ===== 优化2：整数运算替代浮点运算 =====
    uint64_t max_variance = 0;
    uint8_t best_threshold = last_best_threshold;  // 默认用上一帧的值
    uint64_t sumB = 0;
    uint32_t countB = 0;

    // 只遍历 start_t ~ end_t 范围
    for (int t = 0; t < GRAY_LEVELS; t++) {
        countB += pixel_count[t];
        if (countB == 0 || countB == total_pixels) continue;

        uint32_t countF = total_pixels - countB;
        sumB += (uint64_t)pixel_count[t] * t;
        uint64_t sumF = gray_sum - sumB;

        // 只在搜索范围内计算方差
        if (t >= start_t && t <= end_t) {
            int64_t diff = (int64_t)sumB * countF - (int64_t)sumF * countB;
            uint64_t variance = (uint64_t)(diff * diff) / ((uint64_t)countB * countF * total_pixels);

            if (variance > max_variance) {
                max_variance = variance;
                best_threshold = t;
            }
        }
    }

    // 更新历史阈值
    last_best_threshold = best_threshold;

    return best_threshold;
}


//  二值化

void otsu_binarize(uint8_t gray_img[MT9V03X_H][MT9V03X_W])
{
    frame_counter++;

    // 计算大津法阈值,5p
    if (frame_counter % 5 == 0) {
        otsu_threshold = otsu_get_threshold((uint8_t *)gray_img, MT9V03X_W, MT9V03X_H);
        frame_counter = 0;
    }

    // 用当前阈值二值化
    for (int row = 0; row < MT9V03X_H; row++) {
        for (int col = 0; col < MT9V03X_W; col++) {
            binary_img[row][col] = (gray_img[row][col] > otsu_threshold) ? 255 : 0;
        }
    }
}


//  3. 在左右边界之间，统计最长白列（优化版：跳列采样，直接搜索）

#define SAMPLE_STEP 5  // 采样步长，可修改

void find_single_longest_white(void)
{
    int bottom_row = MT9V03X_H - 1;
    int left_b = left_edge[bottom_row];
    int right_b = right_edge[bottom_row];

    // 如果底部边界无效，用默认值
    if (left_b < 0 || left_b >= MT9V03X_W) left_b = 10;
    if (right_b < 0 || right_b >= MT9V03X_W) right_b = MT9V03X_W - 10;
    if (left_b >= right_b) {
        left_b = 10;
        right_b = MT9V03X_W - 10;
    }

    // ===== 直接搜索最长白列，步长 SAMPLE_STEP =====
    int max_height = 0;
    int max_col = left_b;

    for (int col = left_b; col <= right_b; col += SAMPLE_STEP) {
        // 统计当前列的白点高度
        int height = 0;
        for (int row = MT9V03X_H - 1; row >= 0; row--) {
            if (binary_img[row][col] == 0) break;
            height++;
        }
        
        // 更新最大值
        if (height > max_height) {
            max_height = height;
            max_col = col;
        }
    }


    longest_white_col = max_col;    // 最长白列列号
    search_top_line = max_height;   // 截止行 = 最长白列高度

    // 防止越界
    if (search_top_line > MT9V03X_H) search_top_line = MT9V03X_H;
    if (search_top_line < 1) search_top_line = 1;
}
//  4. 从最长白列出发，找底部一行的左右边界

void find_bottom_boundary(void)
{
    int bottom_row = MT9V03X_H - 1;
    int start_col = longest_white_col;  // 从最长白列出发

    // 向左找左边界（寻找白黑黑模式）
    int left_b = start_col;
    for (int col = start_col; col >= 2; col--) {
        if (binary_img[bottom_row][col] == 255 &&
            binary_img[bottom_row][col - 1] == 0 &&
            binary_img[bottom_row][col - 2] == 0) {
            left_b = col;
            break;
        }
        if (col <= 2) {
            left_b = 0;
            break;
        }
    }

    // 向右找右边界（寻找白黑黑模式）
    int right_b = start_col;
    for (int col = start_col; col <= MT9V03X_W - 3; col++) {
        if (binary_img[bottom_row][col] == 255 &&
            binary_img[bottom_row][col + 1] == 0 &&
            binary_img[bottom_row][col + 2] == 0) {
            right_b = col;
            break;
        }
        if (col >= MT9V03X_W - 3) {
            right_b = MT9V03X_W - 1;
            break;
        }
    }

    // 保存底部边界
    left_edge[bottom_row] = left_b;
    right_edge[bottom_row] = right_b;
    
    // 更新中线
    last_bottom_mid = (left_b + right_b) / 2;
}

//  5. 从上一行边界向内缩进扫线（白黑黑判定）

#define SCAN_OFFSET 20  // 向内缩进列数，可修改

void sweep_boundary_lines(void)
{
    int start_row = MT9V03X_H - 1;
    int end_row = MT9V03X_H - search_top_line;
    if (end_row < 0) end_row = 0;

    // 初始化边界和丢线标志
    for (int row = 0; row < MT9V03X_H; row++) {
        left_edge[row] = 0;
        right_edge[row] = MT9V03X_W - 1;
        left_lost[row] = 1;
        right_lost[row] = 1;
    }

    // ===== 从底部向上逐行扫线 =====
    for (int row = start_row; row >= end_row; row--) {
        int left_start, right_start;
        
        if (row == start_row) {
            // 最底行：直接使用底部边界函数求出的边界作为起点
            left_start = left_edge[row];     // 已由 find_bottom_boundary() 设置
            right_start = right_edge[row];   // 已由 find_bottom_boundary() 设置
        } else {
            // 其他行：在当前行的上一行边界基础上向内缩进 SCAN_OFFSET 列
            // 注意：上一行（row+1）的边界已经在上一轮循环中求出来了
            left_start = left_edge[row + 1] + SCAN_OFFSET;
            right_start = right_edge[row + 1] - SCAN_OFFSET;
            
            // 边界保护
            if (left_start < 0) left_start = 0;
            if (right_start >= MT9V03X_W) right_start = MT9V03X_W - 1;
            if (left_start >= right_start) {
                // 如果缩进后交叉，使用中点
                int mid = (left_edge[row + 1] + right_edge[row + 1]) / 2;
                left_start = mid - 5;
                right_start = mid + 5;
                if (left_start < 0) left_start = 0;
                if (right_start >= MT9V03X_W) right_start = MT9V03X_W - 1;
            }
        }

        // ===== 从 left_start 向左扫（找左边界）=====
        int found_left = 0;
        for (int col = left_start; col >= 2; col--) {
            // 标准模式：白黑黑
            if (binary_img[row][col] == 255 &&
                binary_img[row][col - 1] == 0 &&
                binary_img[row][col - 2] == 0) {
                left_edge[row] = col;
                left_lost[row] = 0;
                found_left = 1;
                break;
            }
            // 容错模式：白黑白 + 距离约束
            if (binary_img[row][col] == 255 &&
                binary_img[row][col - 1] == 0 &&
                binary_img[row][col - 2] == 255 &&
                row < MT9V03X_H - 1 &&
                abs(col - left_edge[row + 1]) < 4) {
                left_edge[row] = col;
                left_lost[row] = 0;
                found_left = 1;
                break;
            }
        }
        if (!found_left) {
            left_edge[row] = 0;
            left_lost[row] = 1;
        }

        // ===== 从 right_start 向右扫（找右边界）=====
        int found_right = 0;
        for (int col = right_start; col <= MT9V03X_W - 3; col++) {
            // 标准模式：白黑黑
            if (binary_img[row][col] == 255 &&
                binary_img[row][col + 1] == 0 &&
                binary_img[row][col + 2] == 0) {
                right_edge[row] = col;
                right_lost[row] = 0;
                found_right = 1;
                break;
            }
            // 容错模式：白黑白 + 距离约束
            if (binary_img[row][col] == 255 &&
                binary_img[row][col + 1] == 0 &&
                binary_img[row][col + 2] == 255 &&
                row < MT9V03X_H - 1 &&
                abs(col - right_edge[row + 1]) < 4) {
                right_edge[row] = col;
                right_lost[row] = 0;
                found_right = 1;
                break;
            }
        }
        if (!found_right) {
            right_edge[row] = MT9V03X_W - 1;
            right_lost[row] = 1;
        }

        // 计算中线
        mid_line[row] = (left_edge[row] + right_edge[row]) / 2;
    }
}

//  6. 计算转向误差（指定行范围）

float calc_turn_error(uint8_t start_row, uint8_t end_row)
{
    if (start_row < end_row) {
        uint8_t t = start_row;
        start_row = end_row;
        end_row = t;
    }

    // 防止越界
    int valid_start = MT9V03X_H - search_top_line;
    if (start_row < valid_start) start_row = valid_start;
    if (end_row < valid_start) end_row = valid_start;

    // 限制范围在有效区域内
    if (start_row >= MT9V03X_H) start_row = MT9V03X_H - 1;
    if (end_row < 0) end_row = 0;

    int total_rows = start_row - end_row + 1;
    if (total_rows <= 0) return 0.0f;

    float err_sum = 0;
    float weight_sum = 0;
    int center_col = MT9V03X_W / 2;

    // 将图像分成5份，每份的高度
    float segment_height = (float)(start_row - end_row + 1) / 5.0f;

    for (int row = start_row; row >= end_row; row--) {
        // 计算当前行在第几份（从底部往上数：0=最底部，4=最顶部）
        float pos_from_bottom = (float)(start_row - row) / (start_row - end_row + 1);  // 0~1
        int segment_index = (int)(pos_from_bottom * 5);  // 0~4

        // 权重分配：第2份（index=1）权重最大，向两侧递减
        float weight;
        switch (segment_index) {
            case 0:  weight = 0.8f;  break;  // 最底部（第1份）
            case 1:  weight = 1.5f;  break;  // 第2份 ← 权重最大
            case 2:  weight = 1.0f;  break;  // 第3份
            case 3:  weight = 0.6f;  break;  // 第4份
            case 4:  weight = 0.3f;  break;  // 最顶部（第5份）
            default: weight = 1.0f;  break;
        }

        int mid = (left_edge[row] + right_edge[row]) / 2;
        err_sum += (center_col - mid) * weight;
        weight_sum += weight;
    }

    return (weight_sum > 0) ? (err_sum / weight_sum) : 0.0f;
}


void process_image_pipeline(void)
{
    //  大津法+二值化
    otsu_binarize(mt9v03x_image);

    //  从上一帧中线找底部左右边界
    find_bottom_boundary();

    //  统计双最长白列 
     find_single_longest_white();

    // 向两侧扫线
    sweep_boundary_lines();
}