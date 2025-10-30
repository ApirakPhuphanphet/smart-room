#include <stdint.h>
#include <stdio.h>
#include <math.h>
#define STM32F411xE
#include "stm32f4xx.h"

#include "adc.h"

// Calibration and circuit values
#define VREF         3.3f
#define VCC          3.3f
#define ADC_MAXRES   4095.0f
#define RX           10000.0f // resistor value in voltage divider
#define R0           10000.0f // NTC nominal resistance @ 25C
#define T0           298.15f  // 25C in Kelvin
#define BETA         3950.0f
#define SLOPE       -0.6875f  // For light intensity calculation
#define OFFSET       5.1276f

static float temperature = 0.0f;
static float lightintensity = 0.0f;
static float potentiometer_voltage = 0.0f;
static uint16_t adc_value = 0;

void adc_init(void)
{
    // enable GPIOA clock
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

    // set PA0, PA1, PA4 to analog mode
    GPIOA->MODER |= (0b11 << GPIO_MODER_MODE0_Pos); // PA0 (temp)
    GPIOA->MODER |= (0b11 << GPIO_MODER_MODE1_Pos); // PA1 (light)
    GPIOA->MODER |= (0b11 << GPIO_MODER_MODE4_Pos); // PA4 (pot)

    // enable ADC1 clock
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;

    // setup adc
    ADC1->CR2 = ADC_CR2_ADON;
    ADC1->CR1 &= ~ADC_CR1_SCAN;
    ADC1->SQR1 &= ~ADC_SQR1_L; // only 1 conversion
    ADC1->SMPR2 |= (7 << ADC_SMPR2_SMP0_Pos); // channel 0 (PA0)
    ADC1->SMPR2 |= (7 << ADC_SMPR2_SMP1_Pos); // channel 1 (PA1)
    ADC1->SMPR2 |= (7 << ADC_SMPR2_SMP4_Pos); // channel 4 (PA4)

    SCB->CPACR |= (0b1111 << 20);
    __asm volatile("dsb");
    __asm volatile("isb");
}

float read_adc(uint8_t channel)
{
    if (channel != 0 && channel != 1 && channel != 4)
        return -1.0f; // Invalid channel

    // select channel
    ADC1->SQR3 = (channel & 0x1F); // bits [4:0] (SQ1) -- set channel number

    ADC1->CR2 |= ADC_CR2_SWSTART;
    while (!(ADC1->SR & ADC_SR_EOC));
    volatile uint16_t dummy = ADC1->DR;

    ADC1->CR2 |= ADC_CR2_SWSTART;
    while (!(ADC1->SR & ADC_SR_EOC));
    uint16_t adc_value = ADC1->DR; // read adc

    float adc_voltage = (adc_value * VREF) / ADC_MAXRES;

    if (channel == 0) { // Temp, PA0
        float r_ntc = RX * adc_voltage / (VCC - adc_voltage);
        float temperature = ((BETA * T0) / (BETA + (T0 * logf(r_ntc / R0)))) - 273.15f;
        return temperature;
    } else if (channel == 1) { // Light, PA1
        float r_ldr = RX * adc_voltage / (VREF - adc_voltage);
        float lightintensity = powf(10.0f, (log10f(r_ldr) - OFFSET) / SLOPE);
        return lightintensity;
    } else { // channel == 4, potentiometer
        float potentiometer_voltage = adc_value;
        return potentiometer_voltage;
    }
}
