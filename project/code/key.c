#include "Key.h"

#define KEY_PRESSED     1
#define KEY_UNPRESSED   0

// 按键状态变量（volatile修饰，因为会在中断中修改）
static volatile uint8_t CurrState[KEY_COUNT];
static volatile uint8_t PrevState[KEY_COUNT];

// 按键事件标志
static uint8_t Key_Flag[KEY_COUNT];

// 按键计时器（用于长按判断）
static volatile uint16_t Key_Time[KEY_COUNT];

// 按键状态机状态
static uint8_t S[KEY_COUNT];

// 扫描标志（由中断设置，主循环清除）
static volatile uint8_t Need_Scan = 0;

// 获取单个按键的硬件状态
static uint8_t Key_GetHardwareState(uint8_t n)
{
    uint8_t level = 0;
    
    switch(n)
    {
        case KEY_1:
            level = gpio_get_level(KEY1_PIN);
            break;
        case KEY_2:
            level = gpio_get_level(KEY2_PIN);
            break;
        case KEY_3:
            level = gpio_get_level(KEY3_PIN);
            break;
        case KEY_4:
            level = gpio_get_level(KEY4_PIN);
            break;
        default:
            return KEY_UNPRESSED;
    }
    
    // 根据按键按下有效电平判断
    if (level == KEY_PRESSED_LEVEL)
    {
        return KEY_PRESSED;
    }
    else
    {
        return KEY_UNPRESSED;
    }
}

// 按键硬件初始化
void Key_Init(void)
{
    // 初始化4个按键引脚为上拉输入（如果按键按下为低电平）
    // 如果按键按下为高电平，则改为 GPI_PULL_DOWN
    gpio_init(KEY1_PIN, GPI, GPIO_LOW, GPI_PULL_UP);
    gpio_init(KEY2_PIN, GPI, GPIO_LOW, GPI_PULL_UP);
    gpio_init(KEY3_PIN, GPI, GPIO_LOW, GPI_PULL_UP);
    gpio_init(KEY4_PIN, GPI, GPIO_LOW, GPI_PULL_UP);
    
    // 初始化状态
    for (uint8_t i = 0; i < KEY_COUNT; i++)
    {
        CurrState[i] = KEY_UNPRESSED;
        PrevState[i] = KEY_UNPRESSED;
        Key_Flag[i] = 0;
        Key_Time[i] = 0;
        S[i] = 0;
    }
    
    Need_Scan = 0;
}

// ============ 中断中调用的函数（每1ms调用一次） ============
void Key_ISR_Handler(void)
{
    static uint8_t scan_counter = 0;
    
    // 1. 递减所有按键计时器（每1ms）
    for (uint8_t i = 0; i < KEY_COUNT; i++)
    {
        if (Key_Time[i] > 0)
        {
            Key_Time[i]--;
        }
    }
    
    // 2. 每10ms触发一次扫描标志
    scan_counter++;
    if (scan_counter >= 10)  // 10ms到
    {
        scan_counter = 0;
        
        // 更新按键硬件状态（保存前一次状态，读取当前状态）
        for (uint8_t i = 0; i < KEY_COUNT; i++)
        {
            PrevState[i] = CurrState[i];
            CurrState[i] = Key_GetHardwareState(i);
        }
        
        // 设置扫描标志，通知主循环处理状态机
        Need_Scan = 1;
    }
}

// ============ 主循环中调用的函数 ============
void Key_Process(void)
{
    // 检查是否需要扫描
    if (Need_Scan == 0)
    {
        return;  // 不需要扫描，直接返回
    }
    
    // 清除扫描标志（先清除，防止状态机处理时间过长导致重复触发）
    Need_Scan = 0;
    
    // 运行状态机
    for (uint8_t i = 0; i < KEY_COUNT; i++)
    {
        // ===== 精简后的状态机：只保留单击和长按 =====
        if (S[i] == 0)  // 初始状态：等待按键按下
        {
            if (CurrState[i] == KEY_PRESSED)
            {
                Key_Time[i] = KEY_TIME_LONG;  // 设置长按计时
                S[i] = 1;                     // 进入"按下等待"状态
            }
        }
        else if (S[i] == 1)  // 按键已按下，等待松手或长按
        {
            if (CurrState[i] == KEY_UNPRESSED)
            {
                // 在长按时间内松手 = 单击
                if (Key_Time[i] > 0)
                {
                    Key_Flag[i] |= KEY_SINGLE;
                }
                S[i] = 0;  // 回到初始状态
            }
            else if (Key_Time[i] == 0)
            {
                // 长按时间到
                Key_Flag[i] |= KEY_LONG;
                S[i] = 2;  // 进入"长按等待松手"状态
            }
        }
        else if (S[i] == 2)  // 长按已触发，等待松手
        {
            if (CurrState[i] == KEY_UNPRESSED)
            {
                S[i] = 0;  // 回到初始状态
            }
        }
    }
}

// 检查按键事件
uint8_t Key_Check(uint8_t n, uint8_t Flag)
{
    if (Key_Flag[n] & Flag)
    {
        Key_Flag[n] &= ~Flag;  // 清除标志
        return 1;
    }
    return 0;
}

// 可选：获取按键当前硬件状态（用于调试）
uint8_t Key_GetState(uint8_t n)
{
    if (n < KEY_COUNT)
    {
        return CurrState[n];
    }
    return KEY_UNPRESSED;
}