#include "mode3.h"

#define BINARIZATION_THRESHOLD      ( otsu_threshold )              
uint8_t mode3(void)
{	


	tft180_set_dir(TFT180_CROSSWISE);                                           // 需要先横屏 不然显示不下
   tft180_init();
	  uint8_t display_img[MT9V03X_H][MT9V03X_W];
    
while(1)
	{
	
			
		if(mt9v03x_finish_flag)
		{
			process_image_pipeline();		//图像处理
			
			  // 复制图像到显示缓冲区
            memcpy(display_img, mt9v03x_image, sizeof(display_img));
            
            // 在显示缓冲区上画线
            draw_all_lines(display_img);
//			draw_dual_longest_white_columns(display_img);
            
            // 显示显示缓冲区
            tft180_show_gray_image(0, 0, (const uint8 *)display_img, MT9V03X_W, MT9V03X_H, 160, 120, 0);
//			
			
//			
//			draw_all_lines(mt9v03x_image);		//画出中线，左右边线
//			tft180_show_gray_image(0, 0, (const uint8 *)mt9v03x_image, MT9V03X_W, MT9V03X_H, 160, 120, 0);
			
			
////画出线，但是二值化图像
//			uint8_t temp_img[MT9V03X_H][MT9V03X_W];

//// 复制并扩展
//for (int row = 0; row < MT9V03X_H; row++) {
//    for (int col = 0; col < MT9V03X_W; col++) {
//        temp_img[row][col] = binary_img[row][col] ? 255 : 0;
//    }
//}

//draw_all_lines(temp_img);  // 在复制品上画线
//draw_dual_longest_white_columns(temp_img);
//tft180_show_gray_image(0, 0, (const uint8 *)temp_img, MT9V03X_W, MT9V03X_H, 160, 120, 0);
//			
//			
//			tft180_show_gray_image(0, 0, (const uint8 *)mt9v03x_image, MT9V03X_W, MT9V03X_H, 160, 120, BINARIZATION_THRESHOLD);
			mt9v03x_finish_flag = 0;
		}
		
		
		if (Key_Check(KEY3, KEY_SINGLE))
		{
				return 3;
		}
	
	}
 
	return 3;
}