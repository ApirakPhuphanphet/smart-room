#include <stdint.h>
#define STM32F411xE
#include "stm32f4xx.h"

#include "uart_tx.h"

void UART2_Init(void)
{
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN; //set GPIOA
	RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

	// OUTPUT PA2/3 LOW SPEED
	GPIOA->MODER &= ~(GPIO_MODER_MODER2 | GPIO_MODER_MODER3);
	GPIOA->MODER |= (0b10 << GPIO_MODER_MODER2_Pos) + (0b10 << GPIO_MODER_MODER3_Pos);
	GPIOA->AFR[0] &= ~(GPIO_AFRL_AFRL2 | GPIO_AFRL_AFRL3); //slot 2 and 3
	GPIOA->AFR[0] |= (0b0111 << GPIO_AFRL_AFSEL2_Pos) + (0b0111 << GPIO_AFRL_AFSEL3_Pos);

	// setup usart2
	USART2->CR1 |= USART_CR1_UE; // 1 at bit 13
	USART2->CR1 &= ~USART_CR1_M; // 0 at bit 12
	USART2->CR2 &= ~USART_CR2_STOP; // 00 bit 12 and 13
	USART2->BRR = round(16*(16000000)/(8*(2-0)*115200));
//		USART2->BRR = 0x88;
	USART2->CR1 |= USART_CR1_TE;
}

void UART_TxString(char strOut[]) {
    uint8_t idx = 0; // Use local variable for idx
    while(strOut[idx] != '\0'){
        // Wait until the Transmit Data Register (TDR) is empty (TXE flag set)
        while((USART2->SR & USART_SR_TXE) == 0);
        USART2->DR = (uint16_t)strOut[idx]; // DR is 16-bit, cast char for clarity
        idx++;
    }
}
