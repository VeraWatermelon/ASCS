#include "zf_common_headfile.h"
#include "menu.h"
#include "Key.h"


uint8_t menu(uint8_t roll)
{
	
	tft180_show_string (0,0,"menu ");
	tft180_show_string (10,10,"mode1");
	tft180_show_string (10,20,"mode2");
	tft180_show_string (10,30,"mode3");
	while(1)
	{
		tft180_show_char (0,roll*10,'>');
		if(Key_Check(KEY_2,KEY_SINGLE))
		{
		
			if(roll<3)
			{
				tft180_show_char (0,roll*10,' ');
				roll++;
				tft180_show_char (0,roll*10,'>');
			}
			else
			{
			tft180_show_char (0,roll*10,' ');
			roll=1;
			tft180_show_char (0,roll*10,'>');
			}	
		}	
		if(Key_Check(KEY_1,KEY_SINGLE))
		{
			if(roll>1)
				{
				tft180_show_char (0,roll*10,' ');
				roll--;
				tft180_show_char (0,roll*10,'>');
				}
			else
			{
				tft180_show_char (0,roll*10,' ');
				roll=3;
				tft180_show_char (0,roll*10,'>');
			}
		}
		if(Key_Check(KEY_4,KEY_SINGLE))
		{
			tft180_clear();
			return roll;
		}
	}
}
