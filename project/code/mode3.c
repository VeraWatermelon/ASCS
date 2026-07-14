#include "mode3.h"

uint8_t mode3(void)
{	
//		tft180_clear();
//	 tft180_show_gray_image(
//        0,                          
//        0,                          
//        mt9v03x_image[0],           
//        MT9V03X_W,                  
//        MT9V03X_H,                  
//        MT9V03X_W / 2,               
//        MT9V03X_H / 2,             
//        0                           
//    );
while(1)
	{
	
//		tft180_show_gray_image(0, 0, mt9v03x_image[0], MT9V03X_W, MT9V03X_H, MT9V03X_W / 2, MT9V03X_H / 2, 0);
		if (Key_Check(KEY3, KEY_SINGLE))
    {
			 return 3;
    }
	
	}
	
	return 3;
}