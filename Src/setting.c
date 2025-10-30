#include <stdint.h>
#define STM32F411xE
#include "stm32f4xx.h"

#include <uart_tx.h>
#include <adc.h>
#include <search.h>
#include <setting.h>
#include <display.h>

char  stringOU[50];
uint8_t val;

float poten;
void setting(int8_t *cntdwn_init, float *temp) {
	display_clear();
	display_show_str(36, 0, "Setting");
	GPIOA->ODR |= GPIO_ODR_ODR_5;
    UART_TxString("Setting\n");
    UART_TxString("Time setting\n");
    while((GPIOA->IDR & GPIO_IDR_ID10) != 0) {
    	display_show_str(44, 2, "Timer");
		poten = read_adc(4);
		val = poten/409;
		if(val > 9) val = 9;
		if(val == 0) val = 1;
		*cntdwn_init = val;
        sprintf(stringOU, "%d Seconds", val);
        display_show_str(28, 4, stringOU);
		display_seven_seg(val);
    }
    display_show_str(16, 1, "Temp Setting");
    display_show_str(2, 2, "0=24.0C | 1=24.5C");
    display_show_str(2, 3, "2=25.0C | 3=25.5C");
    display_show_str(2, 4, "4=26.0C | 5=26.5C");
    display_show_str(2, 5, "6=27.0C | 7=27.5C");
    display_show_str(2, 6, "8=28.0C | 9=28.5C");
    for(uint8_t i = 0; i < 8 ; i++){
    	GPIOA->ODR ^= GPIO_ODR_ODR_5;
    	for(uint32_t i = 0; i < 1600000/12; i++){}
    }

    while((GPIOA->IDR & GPIO_IDR_ID10) != 0) {
		poten = read_adc(4);
		val = poten/409;
		switch(val) {
		    case 0: *temp = 24.0; break;
		    case 1: *temp = 24.5; break;
		    case 2: *temp = 25.0; break;
		    case 3: *temp = 25.5; break;
		    case 4: *temp = 26.0; break;
		    case 5: *temp = 26.5; break;
		    case 6: *temp = 27.0; break;
		    case 7: *temp = 27.5; break;
		    case 8: *temp = 28.0; break;
		    case 9: *temp = 28.5; break;
		    default: *temp = 24.0; break;
		}
		display_seven_seg(val);
    }
    GPIOA->ODR &= ~GPIO_ODR_ODR_5;
	display_clear();
}
