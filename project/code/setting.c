#include "setting.h"


uint8_t set(void)
{
	float l=0.20000;
	uint8_t roll=2;
	tft180_show_string(10,10,"t_pid");
	tft180_show_string(20,20,"tm:");
	tft180_show_string(20,30,"td:");
	 tft180_show_int(50,20,threshold_flag,1);
	 tft180_show_int(50,30,otsu_threshold,3);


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
		
		if (Key_Check(KEY4, KEY_SINGLE))
		{
			while(1)
			{
					if(Key_Check(KEY1,KEY_SINGLE))
					{
						switch (roll)
						{
							case 2:
										tft180_show_int(50,50,threshold_flag,1);
										threshold_flag=1;
								break;
							case 3:
								otsu_threshold++;
										tft180_show_int(50,60,otsu_threshold,3);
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
								tft180_show_int(50,50,threshold_flag,1);
								threshold_flag=0;
								break;
							case 3:
								otsu_threshold--;
								tft180_show_int(50,60,otsu_threshold,3);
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