/*
 * flame.c
 *
 * Created on: Oct 14, 2025
 * Author: apira
 */

#include <stdint.h>
#define STM32F411xE
#include "stm32f4xx.h"

#include "flame.h"

void flame_init(void){
    GPIOC->MODER &= ~GPIO_MODER_MODER8; // Set to Input (0b00)
    GPIOC->PUPDR &= ~GPIO_PUPDR_PUPD8;
    GPIOC->PUPDR |= (0b01 << GPIO_PUPDR_PUPD8_Pos); // Set to Pull-up

    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;
    SYSCFG->EXTICR[2] &= ~SYSCFG_EXTICR3_EXTI8_Msk;
    SYSCFG->EXTICR[2] |= (0b0010 << SYSCFG_EXTICR3_EXTI8_Pos); // Set to Port C (0b0010)

    EXTI->IMR |= EXTI_IMR_IM8;          // Enable interrupt request for EXTI Line 8
    EXTI->RTSR |= EXTI_RTSR_TR8;        // Rising edge trigger on EXTI Line 8
    EXTI->FTSR |= EXTI_FTSR_TR8;        // Falling edge trigger on EXTI Line 8

    NVIC_EnableIRQ(EXTI9_5_IRQn);
    NVIC_SetPriority(EXTI9_5_IRQn, 0);
}
