#include "zf_common_headfile.h"

void tft_init()  //屏幕初始化
{
   
 	//  tft180_set_dir(TFT180_PORTAIT);  
	tft180_set_font(TFT180_6X8_FONT);
	tft180_set_color(RGB565_WHITE, RGB565_BLACK);
	tft180_init();
}