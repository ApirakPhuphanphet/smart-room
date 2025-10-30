#include <stdint.h>
#include <stdio.h>
#include <math.h>
#define STM32F411xE
#include "stm32f4xx.h"
#define VREF        3.3f
#define VCC         3.3f
#define ADC_MAXRES  4095.0f
#define RX          10000.0f
#define SLOPE		-0.6875f
#define OFFSET		5.1276f

void light_init(void){
    GPIOA->MODER |= (0b11 << GPIO_MODER_MODE1_Pos); // PA1
    ADC1->CR2 |= ADC_CR2_ADON;
    ADC1->SMPR2 |= ADC_SMPR2_SMP1;
    ADC1->SQR1 &= ~ADC_SQR1_L; // sequence lanth is 1
    ADC1->SQR3 &= ~ADC_SQR3_SQ1; // Clear channel selection
    ADC1->SQR3 |= (1 << ADC_SQR3_SQ1_Pos);

	NVIC_EnableIRQ(ADC_IRQn);
	NVIC_SetPriority(ADC_IRQn,1);

	SCB->CPACR |= (0b1111 << 20);
	__asm volatile("dsb");
	__asm volatile("isb");
}

float read_light(void){
    // Start ADC conversion
    ADC1->CR2 |= ADC_CR2_SWSTART;
    // Wait for conversion complete
    while((ADC1->SR & ADC_SR_EOC) == 0);
    // Calculate voltage
    float adc_voltage = (ADC1->DR * VREF)/ ADC_MAXRES;
    float r_ldr = RX * (adc_voltage / (VREF - adc_voltage));
    float log_resistance = log10(r_ldr);
    float x = (log_resistance - OFFSET) / SLOPE ;
    float lightintensity = powf(10.0f, x);

    return lightintensity;
}
