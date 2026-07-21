#include "mode1.h"

int16_t difspeed=0;
uint8_t run_flag=0;
int16_t speed_l=0;
int16_t speed_r=0;
float 	error=0;
float 	t_pidout=0;


// 浮点数转int，带四舍五入
int16_t FloatToInt_Round(float val)
{
    if (val > 0) return (int)(val + 0.5f);
    else return (int)(val - 0.5f);
}



uint8_t mode1(void)
{

	while(1)
	{
		//======================发车====================
		if (Key_Check(KEY4, KEY_SINGLE))//发车
		{
			run_flag=1;	
		}
		//=============================================
		
		

		//================图像检测+pid控制输出===========
		
		if(run_flag==1)
		{
			process_image_pipeline();				//大津法+最长白列	--中线
			error=calc_turn_error(0,95);    //偏差计算

			t_pidout=PID_Inc_Update(t_pid, 0, error) ;	//pid
			
			difspeed=FloatToInt_Round(t_pidout);		//此处可做处理，暂时int四舍五入，可以之后考虑*10*2这种

			speed_left(speedori-difspeed);		//输出电机
			speed_right(speedori+difspeed);
			
			
		//==速度环===
//			speed_left_target=speedori-difspeed;
//			speed_right_target=speedori+difspeed;
//			speed_left_pidout=PID_Inc_Update(speed_left_pid, speed_left_target, encoder_data_1);
//			speed_right_pidout=PID_Inc_Update(speed_right_pid, speed_right_target, encoder_data_2);
//			speed_l+=FloatToInt_Round(speed_left_pidout);
//			speed_left(speed_l);
//			speed_r+=FloatToInt_Round(speed_right_pidout);
//			speed_right(speed_r);
			
			
			
			
			
			
			
			
		}
		
		
		// //==================坡道判断===============
		
		// if(p()==1)				//上坡加速
		// {
		// 	speedori+=100;
		// }
		// else if(p()==2)			//下坡减速
		// {
		// 	speedori-=200;
		// }
		// else if(p()==3)
		// {
		// 	speedori+=100;
		// }
		// //===================end=================
					
		if (Key_Check(KEY3, KEY_SINGLE))
		{
			run_flag=0;	
			return 1;
		}		
	}
		
	return 1;
}
