#include <stdint.h>
#define STM32F411xE
#include "stm32f4xx.h"

#include "poten.h"

void poten_init(void){
    GPIOA->MODER |= (0b11 << GPIO_MODER_MODE4_Pos); // PA4
    ADC1->CR2 |= ADC_CR2_ADON;
    ADC1->SQR1 &= ~ADC_SQR1_L; // sequence lanth is 1
    ADC1->SQR3 &= ~ADC_SQR3_SQ1; // Clear channel selection
    ADC1->SQR3 |= (4 << ADC_SQR3_SQ1_Pos);
    ADC1->SMPR2 |= ADC_SMPR2_SMP0;

	NVIC_EnableIRQ(ADC_IRQn);
	NVIC_SetPriority(ADC_IRQn,1);

	SCB->CPACR |= (0b1111 << 20);
	__asm volatile("dsb");
	__asm volatile("isb");
}

float read_poten(void){
	ADC1->CR2 |= (ADC_CR2_SWSTART);
	while((ADC1->SR & ADC_SR_EOC) == 0);
	return ADC1->DR;
}
