#include <stdint.h>
#define STM32F411xE
#include "stm32f4xx.h"

#include "seven_seg.h"

void seven_seg_Init(void)
{
    // Output pins: PC7, PA8, PB10, PA9
    // PC7
    GPIOC->MODER &= ~(GPIO_MODER_MODER7);
    GPIOC->MODER |= (0b01 << GPIO_MODER_MODER7_Pos);
    GPIOC->OTYPER &= ~(GPIO_OTYPER_OT7);
    GPIOC->OSPEEDR &= ~(GPIO_OSPEEDR_OSPEED7);

    // PA8
    GPIOA->MODER &= ~(GPIO_MODER_MODER8);
    GPIOA->MODER |= (0b01 << GPIO_MODER_MODER8_Pos);
    GPIOA->OTYPER &= ~(GPIO_OTYPER_OT8);
    GPIOA->OSPEEDR &= ~(GPIO_OSPEEDR_OSPEED8);

    // PA9
    GPIOA->MODER &= ~(GPIO_MODER_MODER9);
    GPIOA->MODER |= (0b01 << GPIO_MODER_MODER9_Pos);
    GPIOA->OTYPER &= ~(GPIO_OTYPER_OT9);
    GPIOA->OSPEEDR &= ~(GPIO_OSPEEDR_OSPEED9);

    // PB10
    GPIOB->MODER &= ~(GPIO_MODER_MODER10);
    GPIOB->MODER |= (0b01 << GPIO_MODER_MODER10_Pos);
    GPIOB->OTYPER &= ~(GPIO_OTYPER_OT10);
    GPIOB->OSPEEDR &= ~(GPIO_OSPEEDR_OSPEED10);

}

void display_seven_seg(int8_t val)
{
    // Output binary value using 4 output pins
    if (val & 0x01) {
        GPIOC->ODR |= GPIO_ODR_OD7;
    } else {
        GPIOC->ODR &= ~GPIO_ODR_OD7;
    }

    if (val & 0x02) {
        GPIOA->ODR |= GPIO_ODR_OD8;
    } else {
        GPIOA->ODR &= ~GPIO_ODR_OD8;
    }

    if (val & 0x04) {
        GPIOB->ODR |= GPIO_ODR_OD10;
    } else {
        GPIOB->ODR &= ~GPIO_ODR_OD10;
    }

    if (val & 0x08) {
        GPIOA->ODR |= GPIO_ODR_OD9;
    } else {
        GPIOA->ODR &= ~GPIO_ODR_OD9;
    }

}

void blink(void){
	GPIOA->ODR ^= GPIO_ODR_OD9;
	GPIOB->ODR ^= GPIO_ODR_OD10;
	GPIOA->ODR ^= GPIO_ODR_OD8;
	GPIOC->ODR ^= GPIO_ODR_OD7;
	for(uint32_t i = 0; i < 16000000/12; i++){

	}
}
