#include "mode2.h"
float l=0.20000; //步长

uint8_t mode2(void)
{
	uint8_t roll=2;
	tft180_show_string(10,10,"t_pid");
	tft180_show_string(20,20,"kp:");
	tft180_show_string(20,30,"ki:");
	tft180_show_string(20,40,"kd:");
	tft180_show_string(20,50,"tm:");
	tft180_show_string(20,60,"td:");
	tft180_show_float(50,20,t_pid->kp,2,3);
	tft180_show_float(50,30,t_pid->ki,2,3);
	tft180_show_float(50,40,t_pid->kd,2,3);	
	// tft180_show_int(50,50,,1);
	// tft180_show_int(50,60,,3);


	while(1)
	{
		tft180_show_char (10,roll*10,'>');
		if(Key_Check(KEY2,KEY_SINGLE))
		{
		
			if(roll<6)
			{
				tft180_show_char (10,roll*10,' ');
				roll++;
				tft180_show_char (10,roll*10,'>');
			}
			else
			{
			tft180_show_char (10,roll*10,' ');
			roll=2;
			tft180_show_char (10,roll*10,'>');
			}	
		}	
		if(Key_Check(KEY1,KEY_SINGLE))
		{
			if(roll>2)
				{
				tft180_show_char (10,roll*10,' ');
				roll--;
				tft180_show_char (10,roll*10,'>');
				}
			else
			{
				tft180_show_char (10,roll*10,' ');
				roll=6;
				tft180_show_char (10,roll*10,'>');
			}
		}
		
		if (Key_Check(KEY4, KEY_SINGLE))//确认，进入调参模式
		{
			while(1)
			{
					if(Key_Check(KEY1,KEY_SINGLE))
					{
						switch (roll)
						{
							case 2:
								t_pid->kp+=l;
								tft180_show_float(50,20,t_pid->kp,2,3);
								break;
							case 3:
								t_pid->ki+=l;
								tft180_show_float(50,30,t_pid->ki,2,3);
								break;
							case 4:
								t_pid->kd+=l;
								tft180_show_float(50,40,t_pid->kd,2,3);	
								break;
							case 5:
								//标志位改变
								//tft180_show_int(50,50,,1);//标志位显示
								break;
							case 6:
							// tft180_show_int(50,60,,3);
							//阈值+1
							break;
							default:  
							break;
						}
						

					}
					if(Key_Check(KEY2,KEY_SINGLE))
					{
						switch (roll)
						{
							case 2:
								t_pid->kp-=l;
								tft180_show_float(50,20,t_pid->kp,2,3);
								break;
							case 3:
								t_pid->ki-=l;
								tft180_show_float(50,30,t_pid->ki,2,3);
								break;
							case 4:
								t_pid->kd-=l;
								tft180_show_float(50,40,t_pid->kd,2,3);	
								break;
							case 6:
								//阈值-1
								// tft180_show_int(50,60,,3);
								break;
							default:  
							break;
						}
					}
					if (Key_Check(KEY3, KEY_SINGLE))
					{
						break;
					}
			}
		}

		if (Key_Check(KEY3, KEY_SINGLE))
		{
			return 2;
		}
		
	}
		
	return 2;
}