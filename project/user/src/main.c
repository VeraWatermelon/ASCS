/*********************************************************************************************************************
* MM32F327X-G8P Opensourec Library 即（MM32F327X-G8P 开源库）是一个基于官方 SDK 接口的第三方开源库
* Copyright (c) 2022 SEEKFREE 逐飞科技
* 
* 本文件是 MM32F327X-G8P 开源库的一部分
* 
* MM32F327X-G8P 开源库 是免费软件
* 您可以根据自由软件基金会发布的 GPL（GNU General Public License，即 GNU通用公共许可证）的条款
* 即 GPL 的第3版（即 GPL3.0）或（您选择的）任何后来的版本，重新发布和/或修改它
* 
* 本开源库的发布是希望它能发挥作用，但并未对其作任何的保证
* 甚至没有隐含的适销性或适合特定用途的保证
* 更多细节请参见 GPL
* 
* 您应该在收到本开源库的同时收到一份 GPL 的副本
* 如果没有，请参阅<https://www.gnu.org/licenses/>
* 
* 额外注明：
* 本开源库使用 GPL3.0 开源许可证协议 以上许可申明为译文版本
* 许可申明英文版在 libraries/doc 文件夹下的 GPL3_permission_statement.txt 文件中
* 许可证副本在 libraries 文件夹下 即该文件夹下的 LICENSE 文件
* 欢迎各位使用并传播本程序 但修改内容时必须保留逐飞科技的版权声明（即本声明）
* 
* 文件名称          main
* 公司名称          成都逐飞科技有限公司
* 版本信息          查看 libraries/doc 文件夹内 version 文件 版本说明
* 开发环境          IAR 8.32.4 or MDK 5.37
* 适用平台          MM32F327X_G8P
* 店铺链接          https://seekfree.taobao.com/
* 
* 修改记录
* 日期              作者                备注
* 2022-08-10        Teternal            first version
********************************************************************************************************************/

#include "zf_common_headfile.h"
#include "global.h"
#include "zf_driver_gpio.h"
#include "key.h"
#include "tft.h"
#include "encoder.h"
#include "motor.h"
#include "menu.h"
#include "mode1.h"//发车
#include "setting.h"
#include "mode2.h"//调参
#include "mode3.h"//摄像头图像-灰度
#include "mode4.h"//摄像头图像-二值化
#include "zf_device_mt9v03x.h"  
#include "zf_device_ips200.h"
#include "imad.h"
#include "pid.h"
#include "stdint.h"


#define count_imu  (100)
#define count_enoder (50)

int16_t speedori=800;       //默认初始速度
uint8_t S=1;              
uint8_t imucnt=0,encodercnt=0;  
float speed_left_pidout=0,speed_right_pidout=0;
int16_t speed_left_target=0,speed_right_target=0;


PID_Inc_t t_pid_data = {        
    .kp = 1.2f,
    .ki = 0.0f,
    .kd = 0.0f,
    .Error0 = 0.0f,
    .Error1 = 0.0f,
    .Error2 = 0.0f,
    .OutMax = 1000.0f,
    .OutMin = -1000.0f,
    .DeltaOut = 0.0f
};  
PID_Inc_t *t_pid = &t_pid_data;
PID_Inc_t speed_left_pid_data = {        
    .kp = 1.2f,
    .ki = 0.0f,
    .kd = 0.0f,
    .Error0 = 0.0f,
    .Error1 = 0.0f,
    .Error2 = 0.0f,
    .OutMax = 1000.0f,
    .OutMin = -1000.0f,
    .DeltaOut = 0.0f
};  
PID_Inc_t *speed_left_pid = &speed_left_pid_data;


PID_Inc_t speed_right_pid_data = {        
    .kp = 1.2f,
    .ki = 0.0f,
    .kd = 0.0f,
    .Error0 = 0.0f,
    .Error1 = 0.0f,
    .Error2 = 0.0f,
    .OutMax = 1000.0f,
    .OutMin = -1000.0f,
    .DeltaOut = 0.0f
};  
PID_Inc_t *speed_right_pid = &speed_right_pid_data;

// **************************** 代码区域 ****************************

void pit_handler (void)//1ms
{
    
     imucnt++;
     encodercnt++;

    if(imucnt%count_imu == 0)       //imu读取
    {
       imu963ra_get_acc();
       imucnt=0;
    }

    if(encodercnt%count_enoder == 0)
    {
        encoder_data_1 = encoder_get_count(ENCODER_1);  //编码器读取
        encoder_data_2 = encoder_get_count(ENCODER_2);

        encoder_clear_count(ENCODER_1);  //编码器清空
        encoder_clear_count(ENCODER_2);  
        encodercnt=0;
    }
	speed_left_pidout=PID_Inc_Update(speed_left_pid, speed_left_target, encoder_data_1);
	speed_right_pidout=PID_Inc_Update(speed_right_pid, speed_right_target, encoder_data_2);

             

//=====按键========//
    // 按键是否按下
     Key_ISR_Handler();  
	 //处理按键状态机
     Key_Process();	
}           

int main(void)
{
	
    clock_init(SYSTEM_CLOCK_120M);                                              // 初始化芯片时钟 工作频率为 120MHz
    debug_init();                                                               // 初始化默认 Debug UART

    pit_ms_init(TIM6_PIT, 1);
    interrupt_set_priority(TIM6_IRQn, 1);


    // 2. 初始化
      Key_Init();  	//按键初始化
//      motor_init();	//电机初始化
      tft_init();  	//屏幕初始化
//    imu963ra_init()     //imu初始化
//   encoder_initLSB();   // LSB编码器初始化
     while(1)       //摄像头初始化
    {
        if(mt9v03x_init())
        {
            tft180_show_string(0, 16, "mt9v03x reinit.");
        }
        else
        {
            break;
        }
        system_delay_ms(1000);                                                  // 闪灯表示异常
    }

	system_delay_ms(100); 
		speed_left(800);
		speed_right(800);

  while(1)
  {
//======菜单设计===
/*
		 1.发车
		 2.set
		 3.pid
		 4.二值化图像
		 5.灰度图	 
*/
			S = menu(S);
		
			if(S==1)
			{
				tft180_show_string (0,0,"mode1");
				S=mode1();
			}
			else if (S==2)
			{
				S=set();
				tft180_show_string (0,0,"mode2");
			}
			
			else if (S==3)
			{
				tft180_show_string (0,0,"mode3");
				S=mode2();
				tft180_clear();
			}
			
			else if (S==4)
			{
				// tft180_show_string (0,0,"mode4");
				S=mode4();
				tft180_clear();
				tft180_set_dir(TFT180_PORTAIT); 
				tft180_init();
				
			}
			
			else if (S==5)
			{
				// tft180_show_string (0,0,"mode5");
				S=mode3();
				tft180_clear();
				tft180_set_dir(TFT180_PORTAIT); 
				tft180_init();
			}
					
			
  }
   
}

                                    

// **************************** 代码区域 ****************************



//if (Key_Check(KEY_1, KEY_SINGLE))
 //        {
 //            // KEY1 单击事件
 //             		tft180_show_char (0,1*10,' ');
 //        }
 //				if (Key_Check(KEY_2, KEY_SINGLE))
 //        {
 //            // KEY1 单击事件
 //             		tft180_show_char (0,1*10,'>');
//        }
//	// SysTick中断服务函数（每1ms调用）
//void SysTick_Handler(void)
//{}
	
		// 3. 配置SysTick定时器为1ms中断
    // if (SysTick_Config(SYSTEM_CLOCK_120M / 1000)) 
    // {
    //     while(1);
    // }	
	