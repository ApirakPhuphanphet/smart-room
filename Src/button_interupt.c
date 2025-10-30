#include <stdint.h>
#define STM32F411xE
#include "stm32f4xx.h"

#include "button_interupt.h"

void button_interupt_init(void) {
    // INPUT PB3 as Motion button
    GPIOB->MODER &= ~GPIO_MODER_MODER3;
    GPIOB->PUPDR &= ~GPIO_PUPDR_PUPD3;
    GPIOB->PUPDR |= (0b01 << GPIO_PUPDR_PUPD3_Pos);

    // INPUT PA10 as Setting button
    GPIOA->MODER &= ~GPIO_MODER_MODER10;
    GPIOA->PUPDR &= ~GPIO_PUPDR_PUPD10;
    GPIOA->PUPDR |= (0b01 << GPIO_PUPDR_PUPD10_Pos);

    // INPUT PB4 as light button
    GPIOB->MODER &= ~GPIO_MODER_MODER4;
    GPIOB->PUPDR &= ~GPIO_PUPDR_PUPD4;
    GPIOB->PUPDR |= (0b01 << GPIO_PUPDR_PUPD4_Pos); // 0b01 is pull-up push==0

    // INPUT PB5 as AC button
    GPIOB->MODER &= ~GPIO_MODER_MODER5;
    GPIOB->PUPDR &= ~GPIO_PUPDR_PUPD5;
    GPIOB->PUPDR |= (0b01 << GPIO_PUPDR_PUPD5_Pos);


    // --- Setup EXTI Line 3 for PB3 ---
    EXTI->IMR |= EXTI_IMR_IM3;          // Enable interrupt request for EXTI Line 3
    EXTI->RTSR |= EXTI_RTSR_TR3;        // Rising edge trigger on EXTI Line 3
    EXTI->FTSR |= EXTI_FTSR_TR3;        // Falling edge trigger on EXTI Line 3
    SYSCFG->EXTICR[0] &= ~SYSCFG_EXTICR1_EXTI3_Msk; // Clear bits for EXTI3 (Port Selection)
    SYSCFG->EXTICR[0] |= (0b0001 << SYSCFG_EXTICR1_EXTI3_Pos); // Set to Port B (0b0001)
    NVIC_EnableIRQ(EXTI3_IRQn);
    NVIC_SetPriority(EXTI3_IRQn, 1);

    // --- Setup EXTI Line 4 for PB4 ---
    EXTI->IMR |= EXTI_IMR_IM4;          // Enable interrupt request for EXTI Line 4
    EXTI->RTSR |= EXTI_RTSR_TR4;        // Rising edge trigger on EXTI Line 4
    EXTI->FTSR |= EXTI_FTSR_TR4;        // Falling edge trigger on EXTI Line 4
    SYSCFG->EXTICR[1] &= ~SYSCFG_EXTICR2_EXTI4_Msk; // Clear bits for EXTI4 (Port Selection)
    SYSCFG->EXTICR[1] |= (0b0001 << SYSCFG_EXTICR2_EXTI4_Pos); // Set to Port B (0b0001)
    NVIC_EnableIRQ(EXTI4_IRQn);
    NVIC_SetPriority(EXTI4_IRQn, 1);

    // --- Setup EXTI Line 5 for PB5 ---
    EXTI->IMR |= EXTI_IMR_IM5;          // Enable interrupt request for EXTI Line 5
    EXTI->RTSR |= EXTI_RTSR_TR5;        // Rising edge trigger on EXTI Line 5
    EXTI->FTSR |= EXTI_FTSR_TR5;        // Falling edge trigger on EXTI Line 5
    SYSCFG->EXTICR[1] &= ~SYSCFG_EXTICR2_EXTI5_Msk; // Clear bits for EXTI3 (Port Selection)
    SYSCFG->EXTICR[1] |= (0b0001 << SYSCFG_EXTICR2_EXTI5_Pos); // Set to Port B (0b0001)
    NVIC_EnableIRQ(EXTI9_5_IRQn);
    NVIC_SetPriority(EXTI9_5_IRQn, 1);

    // --- Setup EXTI Line 10 for PA10 ---
    EXTI->IMR |= EXTI_IMR_IM10;         // Enable interrupt request for EXTI Line 10
    EXTI->RTSR |= EXTI_RTSR_TR10;       // Rising edge trigger on EXTI Line 10
    EXTI->FTSR |= EXTI_FTSR_TR10;       // Falling edge trigger on EXTI Line 10
    SYSCFG->EXTICR[2] &= ~SYSCFG_EXTICR3_EXTI10_Msk; // Clear bits for EXTI10 (Port Selection)
    SYSCFG->EXTICR[2] |= (0b0000 << SYSCFG_EXTICR3_EXTI10_Pos); // Set to Port A (0b0000)
    NVIC_EnableIRQ(EXTI15_10_IRQn); // Enabled once for all lines 10-15

    NVIC_SetPriority(EXTI15_10_IRQn, 1); // Highest priority
    NVIC_SetPriority(EXTI9_5_IRQn, 0); // (Redundant if done above, but harmless)
}
