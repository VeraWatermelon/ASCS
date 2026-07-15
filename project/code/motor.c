#include "motor.h"


#define MOTOR_DIR_LEFT  A1
#define MOTOR_DIR_RIGHT B5
#define MOTOR_PWM_LEFT  TIM5_PWM_CH1_A0
#define MOTOR_PWM_RIGHT TIM3_PWM_CH1_B4

void speed_left(int16_t speed)
{
    if(speed>=0)
    {
        gpio_set_level(MOTOR_DIR_LEFT, 1); //正转
    }
    else if (speed<0)
    {
        gpio_set_level(MOTOR_DIR_LEFT, 0); //反转
        speed=-speed;
    }
    //限幅&&死区
    if(speed<10)
    speed=10;
    pwm_set_duty(MOTOR_PWM_LEFT,speed);
}

void speed_right(int16_t speed)
{
    if(speed>=0)
    {
        gpio_set_level(MOTOR_DIR_RIGHT, 1); //正转

    }
    else if (speed<0)
    {
        gpio_set_level(MOTOR_DIR_RIGHT, 0); //反转
        speed=-speed;
    }
    //限幅&&死区
    if(speed<10)
    speed=10;
    pwm_set_duty(MOTOR_PWM_RIGHT,speed);
    
}

void motor_init()
{
    pwm_init(MOTOR_PWM_LEFT, 17000, 0);
    pwm_init(MOTOR_PWM_RIGHT, 17000, 0);
    gpio_init(MOTOR_DIR_LEFT, GPO, GPIO_HIGH, GPO_PUSH_PULL);
    gpio_init(MOTOR_DIR_RIGHT, GPO, GPIO_HIGH, GPO_PUSH_PULL);

}