#ifndef IMAD_H
#define IMAD_H

#include "zf_common_headfile.h"

// 二值化图像 (全局)
extern uint8_t binary_img[MT9V03X_H][MT9V03X_W];

// 边界线数组
extern int16_t left_edge[MT9V03X_H];
extern int16_t right_edge[MT9V03X_H];
extern int16_t mid_line[MT9V03X_H];

// 状态信息
extern uint8_t search_top_line;          // 搜索截止行（从底部往上）
extern uint8_t threshold_flag;
extern int16_t left_anchor_col;          // 左锚点列号
extern int16_t right_anchor_col;         // 右锚点列号
extern uint8_t left_lost[MT9V03X_H];
extern uint8_t right_lost[MT9V03X_H];

// 函数声明
void process_image_pipeline(void);
void otsu_binarize(uint8_t gray_img[MT9V03X_H][MT9V03X_W]);
void generate_binary_image(void);
void find_bottom_boundary(void);
void find_dual_longest_white(void);
void sweep_boundary_lines(void);
float calc_turn_error(uint8_t start_row, uint8_t end_row);

#endif

/*
流程：
大津法求出阈值：1.阈值限制-赛道不均匀 2.画面暗/反光-根据阈值调摄像头曝光时间
|
二值化:3.大津法5p一次   7.二值化要拿开闭运算再来一遍吗
|
找边界(速度+准+元素识别)，整个方法都可以换
    {
        4.中点是什么的中点
        5.底边界无效，默认值
        6.最长白列应该遇到黑就停止吗，噪点？
        7.最长白列的逻辑靠谱吗
        8.截止行
        9.丢线
        10，容错模式，离上一边界绝对值多少
        11.初始化边界有必要每次都。。吗

    }
中线输入（准确性，前瞻性）
    {
        12.从哪里开始考虑
        13.每部分权重多少

    }
pid（error与pwm差速）14.
15.控制电机 速度环



16.为什么会断线：识别的必然结果，除了种子生长八阈值应该是无解了，可以只取近处，不过断线依旧具有参考意义 


别玩了bro
把改买的买了（fast，能装的装上
先调摄像头
元素
东西到了装上开跑

没有速度环，先手动补差速
买编码器
imu角度环
元素识别
十字：都丢线?
圆环:
坡道

丢线处理

对比度+双阈值(left和差法）来二值化+种子生长下？八邻域

可以/应该调节的
1.大津法：通过类间方差最大，类内方差最小，分出背景和赛道
阈值限幅
画面暗/反光-根据阈值调摄像头曝光时间
阈值限制-赛道不均匀
光照不均匀-有影响
2.边界寻找。距离约束有容错
3.加权求中线，范围和加权方法
*/