#include <stdint.h>
#include <math.h>
#define STM32F411xE
#include "stm32f4xx.h"

#define VREF 3.3f
#define VCC 3.3f
#define ADC_MAXRES 4095.0f
#define RX 1000.0f
#define R0 1000.0f
#define T0 298.15f
#define BETA 3950.0f

#include "temp.h"

void temp_init(void){
    GPIOA->MODER |= (0b11 << GPIO_MODER_MODE0_Pos); // PA0
    ADC1->CR2 |= ADC_CR2_ADON;
    ADC1->SMPR2 |= ADC_SMPR2_SMP0;
    ADC1->SQR1 &= ~ADC_SQR1_L; // sequence lanth is 1
    ADC1->SQR3 &= ~ADC_SQR3_SQ1; // Clear channel selection
    ADC1->SQR3 |= (0 << ADC_SQR3_SQ1_Pos);

	NVIC_EnableIRQ(ADC_IRQn);
	NVIC_SetPriority(ADC_IRQn,1);

	SCB->CPACR |= (0b1111 << 20);
	__asm volatile("dsb");
	__asm volatile("isb");
}

float read_temp(void) {
	ADC1->CR2 |= (ADC_CR2_SWSTART);
	while((ADC1->SR & ADC_SR_EOC) == 0);

	float adc_voltage = (ADC1->DR * VREF)/ ADC_MAXRES;
	float r_ntc = RX * adc_voltage / (VCC - adc_voltage);
	float temperature = ((BETA * T0) / (T0*log(r_ntc/R0) + BETA)) - 273.15f;
	return temperature;

}
