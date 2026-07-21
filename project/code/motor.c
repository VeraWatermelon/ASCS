#include "motor.h"


#define MOTOR_DIR_LEFT  A1
//#define MOTOR_DIR_RIGHT C0
#define MOTOR_DIR_RIGHT B5
#define MOTOR_PWM_LEFT  TIM5_PWM_CH1_A0
//#define MOTOR_PWM_RIGHT TIM3_PWM_CH3_B0
#define MOTOR_PWM_RIGHT TIM3_PWM_CH1_B4
#define MAXSPEED (8000)					//限幅&&死区
#define MINSPEED (80)

uint8_t p_flag=0;
int8_t az_restrict=9;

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
    if(0<speed&&speed<MINSPEED)
    speed=MINSPEED;
		if(speed>MAXSPEED)
		speed=MAXSPEED;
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
    if(0<speed&&speed<MINSPEED)
    speed=MINSPEED;
		if(speed>MAXSPEED)
		speed=MAXSPEED;
    pwm_set_duty(MOTOR_PWM_RIGHT,speed);   
}


void motor_init()
{
    pwm_init(MOTOR_PWM_LEFT, 17000, 1);
    pwm_init(MOTOR_PWM_RIGHT, 17000, 1);
    gpio_init(MOTOR_DIR_LEFT, GPO, GPIO_HIGH, GPO_PUSH_PULL);
    gpio_init(MOTOR_DIR_RIGHT, GPO, GPIO_HIGH, GPO_PUSH_PULL);

}


uint8_t p(void)
{
    static int16_t last_imu963ra_acc_x=0,last_imu963ra_acc_z=0;
    if(p_flag==0&&imu963ra_acc_z<az_restrict)//上坡
    {
	  p_flag=1;
      return 1;
    }
    else if(p_flag==1&&imu963ra_acc_z>az_restrict)//下坡
    {
	  p_flag=2;
      return 2;
    }
    else if(p_flag==2&&imu963ra_acc_z>az_restrict)//下坡
    {
	  p_flag=0;
      return 3;
    }
    
    return 0;
}

//imu963ra_acc_x

