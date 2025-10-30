#include <stdint.h>
#define STM32F411xE
#include "stm32f4xx.h"
#include <stdbool.h>
#include <stdio.h>

#include <uart_tx.h>
#include <seven_seg.h>
#include <output.h>
#include <button_interupt.h>
#include <setting.h>
#include <adc.h>
#include <display.h>
#include <buzzer.h>

uint8_t ac_btnSts_cur;
uint8_t ac_btnSts_del;

uint8_t light_btnSts_cur;
uint8_t light_btnSts_del;

bool counting = false;

uint32_t threshold = 16000000/12;
int8_t cnt_init = 9;
int8_t cntdwn;
float temp_threshold = 25.0f;
float light_threshold = 500.0f;
float temp;
float light;

char stringO[50];
char temp_format[10];
char light_format[10];

void delay_ms(uint32_t ms) {
    for(volatile uint32_t i = 0; i < ms * 4000; i++);
}

void EXTI9_5_IRQHandler(void) {
	// ac
    if ((EXTI->PR & EXTI_PR_PR5) != 0) {
        ac_btnSts_cur = ((GPIOB->IDR >> GPIO_IDR_ID5_Pos) & 0x01);
        if ((ac_btnSts_cur == 0) && (ac_btnSts_del == 1)) {
            GPIOA->ODR ^= GPIO_ODR_ODR_7; // Toggle LED on PA7
        }
        ac_btnSts_del = ac_btnSts_cur;
        EXTI->PR = EXTI_PR_PR5; // Clear interrupt flag
    }

    if ((EXTI->PR & EXTI_PR_PR8) != 0) {
        // Check if fire signal is active (PC8 == 1)
        if ((GPIOC->IDR >> GPIO_IDR_ID8_Pos) & 0x01) {
            display_clear();
            display_show_str(44, 3, "FIRE!");

            while ((GPIOC->IDR >> GPIO_IDR_ID8_Pos) & 0x01) {
                UART_TxString("fire\n");
                GPIOB->ODR &= ~GPIO_ODR_ODR_6;
                GPIOA->ODR &= ~GPIO_ODR_ODR_7;
                GPIOA->ODR |= (GPIO_ODR_ODR_6 | GPIO_ODR_ODR_5); // LED ON
                GPIOC->ODR &= ~GPIO_ODR_ODR_6; // Buzzer ON

            }

            GPIOA->ODR &= ~(GPIO_ODR_ODR_6 | GPIO_ODR_ODR_5); // LED OFF
            GPIOC->ODR |= GPIO_ODR_ODR_6; // Buzzer OFF
            display_clear();
        }

        EXTI->PR = EXTI_PR_PR8; // Clear interrupt flag
    }
}


// light
void EXTI4_IRQHandler(void){
    if((EXTI->PR & EXTI_PR_PR4) != 0){
    	//get current status on btn
    	light_btnSts_cur = ((GPIOB->IDR >> GPIO_IDR_ID4_Pos) & 0x01);
    	if((light_btnSts_cur == 0) && (light_btnSts_del == 1)) {
   			GPIOB->ODR ^= GPIO_ODR_ODR_6;
   		} else {

   		}
    	light_btnSts_del = light_btnSts_cur;
        EXTI->PR = EXTI_PR_PR4;
    }
}

// setting
void EXTI3_IRQHandler(void) {
	 if ((EXTI->PR & EXTI_PR_PR3) != 0) {
	    if ((GPIOB->IDR & GPIO_IDR_ID3) == 0) {
	    	setting(&cnt_init, &temp_threshold);
	    }
	    EXTI->PR = EXTI_PR_PR3;
	 }
}

void EXTI15_10_IRQHandler(void) {
	// motion
    // Check for EXTI Line 10 (PA10)
    if ((EXTI->PR & EXTI_PR_PR10) != 0) {
        if ((GPIOA->IDR & GPIO_IDR_ID10) == 0) {
            UART_TxString("Motion!\n");
            if(counting){
            	cntdwn = cnt_init;
            }
            display_seven_seg(cntdwn);
        }
        EXTI->PR = EXTI_PR_PR10;
    }
}

void cntdown(void) {
    UART_TxString("Count down start!\n");
	cntdwn = cnt_init;
	counting = true;
	while(cntdwn >= 0){
		display_seven_seg(cntdwn);
		display_temp();
		display_light();
		for(uint32_t i = 0; i < threshold; i++){

		}
		cntdwn -=1;
	}
	counting = false;
}

char* safe_ftoa_2dp(float f, char *buffer) {
    char *start = buffer;
    if (f < 0) {
        *start++ = '-';
        f = -f;
    }

    int integer_part = (int)f;
    int fractional_part = (int)((f - integer_part) * 100.0f + 0.5f);

    if (fractional_part < 10) {
        snprintf(start, 10, "%d.0%d", integer_part, fractional_part);
    } else {
        snprintf(start, 10, "%d.%d", integer_part, fractional_part);
    }

    return buffer;
}

void display_temp(void){
	temp = read_adc(0);
	safe_ftoa_2dp(temp, temp_format);
    display_show_str(20, 0,"Temperature");
	sprintf(stringO,"%s C",temp_format);
    display_show_str(36, 2,stringO);
    sprintf(stringO,"temp: %s C\n",temp_format);
    UART_TxString(stringO);
}

void display_light(void){
	light = read_adc(1);
	safe_ftoa_2dp(light, light_format);
	display_show_str(4, 4, "Light intensity");
    sprintf(stringO, "%d Lux", (uint16_t)light);
    display_show_str(36, 6,stringO);
    sprintf(stringO, "light: %d Lux\n", (uint16_t)light);
    UART_TxString(stringO);
}


int main(void)
{
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN; // Enable GPIOA clock
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN; // Enable GPIOB clock
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN; // Enable GPIOC clock
	RCC->APB2ENR |= RCC_APB2ENR_ADC1EN; // Enable ADC clock
	RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN; // Enable Interupt clock

	// Initialize Resources
    UART2_Init();
    seven_seg_Init();
    output_Init();
    button_interupt_init();
    adc_init();
    flame_init();
    display_init();
    buzzer_init();

    ac_btnSts_cur = ((GPIOB->IDR >> GPIO_IDR_ID5_Pos) & 0x01);
    ac_btnSts_del = ac_btnSts_cur;

    light_btnSts_cur = ((GPIOB->IDR >> GPIO_IDR_ID3_Pos) & 0x01);
    light_btnSts_del = ac_btnSts_cur;

    cntdwn = cnt_init;
	display_show_str(16, 3, "Start System");
	delay_ms(200);
	display_clear();

	// disable buzzer
    GPIOC->ODR |= GPIO_ODR_ODR_6;
	while(1){
		ADC1->CR2 |= ADC_CR2_SWSTART;
		display_temp();
		display_light();
		if(temp < temp_threshold || light > light_threshold){
			cntdown();
			GPIOA->ODR &= ~GPIO_ODR_ODR_7;
			GPIOB->ODR &= ~GPIO_ODR_ODR_6;
		}
		blink();

	}
}


