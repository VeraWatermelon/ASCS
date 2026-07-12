#ifndef __KEY_H
#define __KEY_H

#include "zf_driver_gpio.h"

#define KEY_COUNT 4

// 按键编号
#define KEY_1   0
#define KEY_2   1
#define KEY_3   2
#define KEY_4   3

// 按键引脚定义（根据你的硬件连接）
#define KEY1_PIN   E2    // 按键1
#define KEY2_PIN   E3    // 按键2
#define KEY3_PIN   E4    // 按键3
#define KEY4_PIN   E5    // 按键4

// 按键有效电平（根据硬件电路设置）
// 如果按键按下为低电平，则设为0；如果为高电平，则设为1
#define KEY_PRESSED_LEVEL  0    // 假设按键按下为低电平（根据实际电路修改）

// 按键事件标志
#define KEY_SINGLE  0x01
#define KEY_LONG    0x02

// 时间参数（单位：ms）
#define KEY_TIME_LONG   1000    // 长按判定时间 2秒
#define KEY_SCAN_PERIOD 10      // 按键扫描周期 10ms

// 函数声明
void Key_Init(void);
void Key_ISR_Handler(void);     // 在1ms中断中调用
void Key_Process(void);         // 在主循环中调用（处理按键状态机）
uint8_t Key_Check(uint8_t n, uint8_t Flag);

#endif