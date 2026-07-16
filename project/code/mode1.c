#include "mode1.h"

int16_t difspeed=0;
uint8_t run_flag=0;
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
		if (Key_Check(KEY4, KEY_SINGLE))//发车
		{
			run_flag=1;	
		}


		
		if(run_flag==1)
		{
			process_image_pipeline();		
			error=calc_turn_error(0,119);    //偏差计算

			t_pidout=PID_Inc_Update(t_pid, 0, error) ;	//pid
			difspeed=FloatToInt_Round(t_pidout);		//此处可做处理，暂时int四舍五入，可以之后考虑*10*2这种

			speed_left(speedori-difspeed);		//输出电机
			speed_right(speedori+difspeed);
		}



					
		if (Key_Check(KEY3, KEY_SINGLE))
		{
			run_flag=0;	
			return 1;
		}		
	}
		
	return 1;
}
