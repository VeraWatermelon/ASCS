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
#include "zf_driver_gpio.h"
#include "key.h"
#include "tft.h"
#include "motor.h"
#include "menu.h"
#include "mode1.h"//发车
#include "mode2.h"//调参
#include "mode3.h"//摄像头图像
#include "zf_device_mt9v03x.h"  
#include "zf_device_ips200.h"
uint8_t S=1;



// **************************** 代码区域 ****************************

// SysTick中断服务函数（每1ms调用）
void SysTick_Handler(void)
{
    // 按键是否按下
    Key_ISR_Handler();  
	
	//处理按键状态机
    Key_Process();	
}



int main(void)
{
	
    clock_init(SYSTEM_CLOCK_120M);                                              // 初始化芯片时钟 工作频率为 120MHz
    debug_init();                                                               // 初始化默认 Debug UART
    
    // 2. 初始化
    Key_Init();  	//按键初始化
	motor_init()	//电机初始化
//    tft_init();  	//屏幕初始化
	  system_delay_ms(100);
		

    // 3. 配置SysTick定时器为1ms中断
    if (SysTick_Config(SYSTEM_CLOCK_120M / 1000)) 
    {
        while(1);
    }
   
		 
		
		ips200_set_dir(IPS200_CROSSWISE);
		ips200_init(IPS200_TYPE_SPI);
		ips200_set_color(RGB565_BLACK, RGB565_WHITE);
		ips200_set_font(IPS200_6X8_FONT);
		ips200_clear();
		
		
//		camera_init(MT9V03X_IMAGE_SIZE, (uint32)MT9V03X_DATA_ADD, (uint32)&mt9v03x_image[0][0]);
		
    while(1)
    {
//			
//			 while(mt9v03x_finish_flag == 0)
//        mt9v03x_finish_flag = 0;
//  // 使用摄像头原始尺寸显示（不缩放）
//ips200_show_gray_image(0, 0, mt9v03x_image[0], 
//                       MT9V03X_W, MT9V03X_H, 
//                       MT9V03X_W, MT9V03X_H, 0);
		
			S = menu(S);
		
			if(S==1)
			{
				tft180_show_string (0,0,"mode1");
				S=mode1();
			}
			else if (S==2)
			{
				tft180_show_string (0,0,"mode2");
				S=mode2();
			}
			else if (S==3)
			{
				// tft180_show_string (0,0,"mode3");
				S=mode3();
//			}
//if (Key_Check(KEY_1, KEY_SINGLE))
//        {
//            // KEY1 单击事件
//             		tft180_show_char (0,1*10,' ');
//        }
//				if (Key_Check(KEY_2, KEY_SINGLE))
//        {
//            // KEY1 单击事件
//             		tft180_show_char (0,1*10,'>');
        }
    }
    
}
// **************************** 代码区域 ****************************
