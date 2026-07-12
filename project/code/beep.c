#include "beep.h"
#include "zf_common_headfile.h"

//????????
void beep_init(void){
	gpio_init(BEEP, GPO, GPIO_LOW, GPO_PUSH_PULL);
}

//????????
void beep_ms(uint16 time){
	gpio_set_level(BEEP, GPIO_HIGH);                                            
	system_delay_ms(time);
	gpio_set_level(BEEP, GPIO_LOW);                                             
}

//??????
void beep_on(void){
	gpio_set_level(BEEP, GPIO_HIGH);                                            

}

//??????
void beep_off(void){
	gpio_set_level(BEEP, GPIO_LOW);                                             

}