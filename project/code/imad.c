#include "imad.h"
#include <math.h>

// ===== 全局变量定义 =====
// 不再需要 binary_img 数组，直接用灰度图像计算
uint8_t binary_img[MT9V03X_H][MT9V03X_W]; // 保留用于显示，但不再作为主要数据

int16_t left_edge[MT9V03X_H];
int16_t right_edge[MT9V03X_H];
int16_t mid_line[MT9V03X_H];
int longest_white_col = 0;

uint8_t search_top_line = 0;
int16_t left_anchor_col = 0;
int16_t right_anchor_col = 0;
uint8_t left_lost[MT9V03X_H];
uint8_t right_lost[MT9V03X_H];

static int16_t last_bottom_mid = MT9V03X_W / 2;
static uint32_t frame_counter = 0;

// ===== 阈值控制 =====
uint8_t threshold_flag = 0;  // 0: 固定阈值  1: 大津法
uint8_t otsu_threshold = 128;  // 当前使用的阈值

// ===== 大津法历史阈值追踪 =====
#define OTSU_SEARCH_RANGE 25
static uint8_t last_best_threshold = 128;
static uint8_t is_first_frame = 1;

// ============================================================
// 辅助：判断像素是否为白色（根据阈值）
// ============================================================
static inline uint8_t is_white(uint8_t pixel, uint8_t th)
{
    return (pixel > th) ? 1 : 0;
}

// ============================================================
// 辅助：判断像素是否为黑色（根据阈值）
// ============================================================
static inline uint8_t is_black(uint8_t pixel, uint8_t th)
{
    return (pixel <= th) ? 1 : 0;
}

// ============================================================
// 大津法（优化版：降采样 + 整数运算 + 局部搜索）
// ============================================================
static uint16_t otsu_get_threshold(uint8_t *gray_ptr, uint16_t width, uint16_t height)
{
    #define GRAY_LEVELS 256
    uint32_t pixel_count[GRAY_LEVELS] = {0};
    uint32_t total_pixels = 0;
    uint64_t gray_sum = 0;

    // 降采样，只取 1/4 像素
    for (uint16_t row = 0; row < height; row += 2) {
        for (uint16_t col = 0; col < width; col += 2) {
            uint8_t val = gray_ptr[row * width + col];
            pixel_count[val]++;
            gray_sum += val;
            total_pixels++;
        }
    }

    // 确定搜索范围（历史阈值追踪）
    int start_t, end_t;
    
    if (is_first_frame) {
        start_t = 0;
        end_t = GRAY_LEVELS - 1;
        is_first_frame = 0;
    } else {
        start_t = (last_best_threshold > OTSU_SEARCH_RANGE) ? 
                  last_best_threshold - OTSU_SEARCH_RANGE : 0;
        end_t = (last_best_threshold + OTSU_SEARCH_RANGE < GRAY_LEVELS) ? 
                last_best_threshold + OTSU_SEARCH_RANGE : GRAY_LEVELS - 1;
    }

    // 计算最佳阈值
    uint64_t max_variance = 0;
    uint8_t best_threshold = last_best_threshold;
    uint64_t sumB = 0;
    uint32_t countB = 0;

    for (int t = 0; t < GRAY_LEVELS; t++) {
        countB += pixel_count[t];
        if (countB == 0 || countB == total_pixels) continue;

        uint32_t countF = total_pixels - countB;
        sumB += (uint64_t)pixel_count[t] * t;
        uint64_t sumF = gray_sum - sumB;

        if (t >= start_t && t <= end_t) {
            int64_t diff = (int64_t)sumB * countF - (int64_t)sumF * countB;
            uint64_t variance = (uint64_t)(diff * diff) / ((uint64_t)countB * countF * total_pixels);

            if (variance > max_variance) {
                max_variance = variance;
                best_threshold = t;
            }
        }
    }

    last_best_threshold = best_threshold;
    return best_threshold;
}


// ============================================================
// 可选：生成二值化图像（仅用于显示）
// ============================================================
void generate_binary_image(void)
{
    uint8_t th = otsu_threshold;
    for (int row = 0; row < MT9V03X_H; row++) {
        for (int col = 0; col < MT9V03X_W; col++) {
            binary_img[row][col] = (mt9v03x_image[row][col] > th) ? 255 : 0;
        }
    }
}

// ============================================================
// 3. 在左右边界之间，统计最长白列（直接从灰度图读取）
// ============================================================
#define SAMPLE_STEP 5

void find_single_longest_white(void)
{
    int bottom_row = MT9V03X_H - 1;
    int left_b = left_edge[bottom_row];
    int right_b = right_edge[bottom_row];
    uint8_t th = otsu_threshold;

    // 如果底部边界无效，用默认值
    if (left_b < 0 || left_b >= MT9V03X_W) left_b = 10;
    if (right_b < 0 || right_b >= MT9V03X_W) right_b = MT9V03X_W - 10;
    if (left_b >= right_b) {
        left_b = 10;
        right_b = MT9V03X_W - 10;
    }

    // 直接搜索最长白列
    int max_height = 0;
    int max_col = left_b;

    for (int col = left_b; col <= right_b; col += SAMPLE_STEP) {
        int height = 0;
        for (int row = MT9V03X_H - 1; row >= 0; row--) {
            if (is_black(mt9v03x_image[row][col], th)) break;  // 遇到黑色停止
            height++;
        }
        
        if (height > max_height) {
            max_height = height;
            max_col = col;
        }
    }

    longest_white_col = max_col;
    search_top_line = max_height;

    if (search_top_line > MT9V03X_H) search_top_line = MT9V03X_H;
    if (search_top_line < 1) search_top_line = 1;
}

// ============================================================
// 4. 从最长白列出发，找底部一行的左右边界
// ============================================================
void find_bottom_boundary(void)
{
    int bottom_row = MT9V03X_H - 1;
    int start_col = longest_white_col;
    uint8_t th = otsu_threshold;

    // 向左找左边界（白黑黑模式）
    int left_b = start_col;
    for (int col = start_col; col >= 2; col--) {
        if (is_white(mt9v03x_image[bottom_row][col], th) &&
            is_black(mt9v03x_image[bottom_row][col - 1], th) &&
            is_black(mt9v03x_image[bottom_row][col - 2], th)) {
            left_b = col;
            break;
        }
        if (col <= 2) {
            left_b = 0;
            break;
        }
    }

    // 向右找右边界（白黑黑模式）
    int right_b = start_col;
    for (int col = start_col; col <= MT9V03X_W - 3; col++) {
        if (is_white(mt9v03x_image[bottom_row][col], th) &&
            is_black(mt9v03x_image[bottom_row][col + 1], th) &&
            is_black(mt9v03x_image[bottom_row][col + 2], th)) {
            right_b = col;
            break;
        }
        if (col >= MT9V03X_W - 3) {
            right_b = MT9V03X_W - 1;
            break;
        }
    }

    left_edge[bottom_row] = left_b;
    right_edge[bottom_row] = right_b;
    last_bottom_mid = (left_b + right_b) / 2;
}

// ============================================================
// 5. 从上一行边界向内缩进扫线（带丢线重试）
// ============================================================
#define SCAN_OFFSET 30

void sweep_boundary_lines(void)
{
    int start_row = MT9V03X_H - 1;
    int end_row = MT9V03X_H - search_top_line;
    uint8_t th = otsu_threshold;
    
    if (end_row < 0) end_row = 0;

    // 初始化边界和丢线标志
    for (int row = 0; row < MT9V03X_H; row++)
    {
        left_edge[row] = 0;
        right_edge[row] = MT9V03X_W - 1;
        left_lost[row] = 1;
        right_lost[row] = 1;
    }

    // ===== 从底部向上逐行扫线 =====
    for (int row = start_row; row >= end_row; row--)
    {
        int left_start, right_start;
        
        if (row == start_row) 
        {
            // 最底行：使用 find_bottom_boundary() 已经求出的边界
            left_start = left_edge[row];
            right_start = right_edge[row];
        } else 
        {
            // 上一行（row+1）的边界已经在上一轮循环中求出来了
            // 在当前行的上一行边界基础上向内缩进 SCAN_OFFSET 列
            left_start = left_edge[row + 1] + SCAN_OFFSET;
            right_start = right_edge[row + 1] - SCAN_OFFSET;
            
            // 边界保护
            if (left_start < 0) left_start = 0;
            if (right_start >= MT9V03X_W) right_start = MT9V03X_W - 1;
            if (left_start >= right_start) 
            {
                // 如果缩进后交叉，使用中点
                int mid = (left_edge[row + 1] + right_edge[row + 1]) / 2;
                left_start = mid - 5;
                right_start = mid + 5;
                if (left_start < 0) left_start = 0;
                if (right_start >= MT9V03X_W) right_start = MT9V03X_W - 1;
            }
        }

        // ===== 从左边界起始点向左扫 =====
        int found_left = 0;
        
        // 第一次尝试：从 left_start 开始找
        for (int col = left_start; col >= 2; col--) 
        {
            // 标准模式：白黑黑
            if (is_white(mt9v03x_image[row][col], th) &&
                is_black(mt9v03x_image[row][col - 1], th) &&
                is_black(mt9v03x_image[row][col - 2], th)) 
            {
                left_edge[row] = col;
                left_lost[row] = 0;
                found_left = 1;
                break;
            }
            // 容错模式：白黑白 + 距离约束
            if (is_white(mt9v03x_image[row][col], th) &&
                is_black(mt9v03x_image[row][col - 1], th) &&
                is_white(mt9v03x_image[row][col - 2], th) &&
                row < MT9V03X_H - 1 &&
                abs(col - left_edge[row + 1]) < 4)
            {
                left_edge[row] = col;
                left_lost[row] = 0;
                found_left = 1;
                break;
            }
        }
        
//        // 如果第一次没找到，用最长白列重试
//        if (!found_left) 
//        {
//            int retry_start = longest_white_col;
//            // 从最长白列向左找
//            for (int col = retry_start; col >= 2; col--) 
//            {
//                if (is_white(mt9v03x_image[row][col], th) &&
//                    is_black(mt9v03x_image[row][col - 1], th) &&
//                    is_black(mt9v03x_image[row][col - 2], th)) 
//                {
//                    left_edge[row] = col;
//                    left_lost[row] = 0;
//                    found_left = 1;
//                    break;
//                }
//                // 容错模式
//                if (is_white(mt9v03x_image[row][col], th) &&
//                    is_black(mt9v03x_image[row][col - 1], th) &&
//                    is_white(mt9v03x_image[row][col - 2], th) &&
//                    row < MT9V03X_H - 1 &&
//                    abs(col - left_edge[row + 1]) < 4)
//                {
//                    left_edge[row] = col;
//                    left_lost[row] = 0;
//                    found_left = 1;
//                    break;
//                }
//            }
//        }
        
        // 还是没找到，使用默认值
        if (!found_left) 
        {
            left_edge[row] = 0;
            left_lost[row] = 1;
        }

        // ===== 从右边界起始点向右扫 =====
        int found_right = 0;
        
        // 第一次尝试：从 right_start 开始找
        for (int col = right_start; col <= MT9V03X_W - 3; col++) 
        {
            // 标准模式：白黑黑
            if (is_white(mt9v03x_image[row][col], th) &&
                is_black(mt9v03x_image[row][col + 1], th) &&
                is_black(mt9v03x_image[row][col + 2], th)) 
            {
                right_edge[row] = col;
                right_lost[row] = 0;
                found_right = 1;
                break;
            }
            // 容错模式：白黑白 + 距离约束
            if (is_white(mt9v03x_image[row][col], th) &&
                is_black(mt9v03x_image[row][col + 1], th) &&
                is_white(mt9v03x_image[row][col + 2], th) &&
                row < MT9V03X_H - 1 &&
                abs(col - right_edge[row + 1]) < 4) 
            {
                right_edge[row] = col;
                right_lost[row] = 0;
                found_right = 1;
                break;
            }
        }
        
//        // 如果第一次没找到，用最长白列重试
//        if (!found_right) 
//        {
//            int retry_start = longest_white_col;
//            // 从最长白列向右找
//            for (int col = retry_start; col <= MT9V03X_W - 3; col++) 
//            {
//                if (is_white(mt9v03x_image[row][col], th) &&
//                    is_black(mt9v03x_image[row][col + 1], th) &&
//                    is_black(mt9v03x_image[row][col + 2], th)) 
//                {
//                    right_edge[row] = col;
//                    right_lost[row] = 0;
//                    found_right = 1;
//                    break;
//                }
//                // 容错模式
//                if (is_white(mt9v03x_image[row][col], th) &&
//                    is_black(mt9v03x_image[row][col + 1], th) &&
//                    is_white(mt9v03x_image[row][col + 2], th) &&
//                    row < MT9V03X_H - 1 &&
//                    abs(col - right_edge[row + 1]) < 4) 
//                {
//                    right_edge[row] = col;
//                    right_lost[row] = 0;
//                    found_right = 1;
//                    break;
//                }
//            }
//        }
        
        // 还是没找到，使用默认值
        if (!found_right) 
        {
            right_edge[row] = MT9V03X_W - 1;
            right_lost[row] = 1;
        }

        // 计算当前行的中线
        mid_line[row] = (left_edge[row] + right_edge[row]) / 2;
        
        // ===== 循环继续，下一轮（row-1）将使用当前行（row）的边界 =====
    }
}

// ============================================================
// 6. 计算转向误差
// ============================================================
float calc_turn_error(uint8_t start_row, uint8_t end_row)
{
    if (start_row < end_row) {
        uint8_t t = start_row;
        start_row = end_row;
        end_row = t;
    }

    int valid_start = MT9V03X_H - search_top_line;
    if (start_row < valid_start) start_row = valid_start;
    if (end_row < valid_start) end_row = valid_start;

    if (start_row >= MT9V03X_H) start_row = MT9V03X_H - 1;
    if (end_row < 0) end_row = 0;

    int total_rows = start_row - end_row + 1;
    if (total_rows <= 0) return 0.0f;

    float err_sum = 0;
    float weight_sum = 0;
    int center_col = MT9V03X_W / 2;
    float segment_height = (float)(start_row - end_row + 1) / 5.0f;

    for (int row = start_row; row >= end_row; row--) {
        float pos_from_bottom = (float)(start_row - row) / (start_row - end_row + 1);
        int segment_index = (int)(pos_from_bottom * 5);

        float weight;
        switch (segment_index) {
            case 0:  weight = 0.8f;  break;
            case 1:  weight = 1.2f;  break;
            case 2:  weight = 1.5f;  break;
            case 3:  weight = 0.6f;  break;
            case 4:  weight = 0.3f;  break;
            default: weight = 1.0f;  break;
        }

        int mid = (left_edge[row] + right_edge[row]) / 2;
        err_sum += (center_col - mid) * weight;
        weight_sum += weight;
    }

    return (weight_sum > 0) ? (err_sum / weight_sum) : 0.0f;
}

// ============================================================
// 主处理流程
// ============================================================
void process_image_pipeline(void)
{
    // 1. 更新阈值（每5帧计算一次大津法）
    
        frame_counter++;
        
        if (threshold_flag == 1) 
        {       
            // 大津法模式：每5帧更新一次
            if (frame_counter % 5 == 0) 
            {
                otsu_threshold = (uint8_t)otsu_get_threshold(
                    (uint8_t *)mt9v03x_image, MT9V03X_W, MT9V03X_H);
                frame_counter = 0;
            }
        }

    
    // 2. 从最长白列找底部边界
    find_bottom_boundary();
    
    // 3. 统计最长白列
    find_single_longest_white();
    
    // 4. 向两侧扫线
    sweep_boundary_lines();
    
    // 可选：生成二值化图像用于显示
    // generate_binary_image();
}

