#include "mode4.h"

#define BINARIZATION_THRESHOLD      ( otsu_threshold )              
uint8_t mode4(void)
{	


	tft180_set_dir(TFT180_CROSSWISE);                                        
   tft180_init();
	  uint8_t display_img[MT9V03X_H][MT9V03X_W];
    
while(1)
	{
		
		if(mt9v03x_finish_flag)
		{
			process_image_pipeline();		
			uint8_t temp_img[MT9V03X_H][MT9V03X_W];
			generate_binary_image();
			for (int row = 0; row < MT9V03X_H; row++) 
			{
				for (int col = 0; col < MT9V03X_W; col++)
				{
					temp_img[row][col] = binary_img[row][col] ? 255 : 0;
				}
			}
			draw_all_lines(temp_img);  
			tft180_show_gray_image(0, 0, (const uint8 *)temp_img, MT9V03X_W, MT9V03X_H, 160, 120, 0);
			mt9v03x_finish_flag = 0;
		}
		
		if (Key_Check(KEY3, KEY_SINGLE))
		{
				return 4;
		}
	
	}
 
	return 4;
}