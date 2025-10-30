#include <stdint.h>
#define STM32F411xE
#include "stm32f4xx.h"

#include "buzzer.h"

void buzzer_init(void){
	// OUTPUT PC6 LOW SPEED as alarm signal
	GPIOC->MODER &= ~(GPIO_MODER_MODER6);
	GPIOC->MODER |= (0b01 << GPIO_MODER_MODER6_Pos);
	GPIOC->OTYPER &= ~(GPIO_OTYPER_OT6);
	GPIOC->OSPEEDR &= ~(GPIO_OSPEEDR_OSPEED6);
}
// ฟังก์ชันสำหรับหน่วงเวลา (ยังคงต้องใช้สำหรับการกระพริบ)
void Delay_ms(volatile uint32_t ms) {
    // ค่าตัวคูณนี้อาจจะต้องปรับตามความเร็ว CPU ของคุณ
    // สำหรับ 16MHz HSI ค่าประมาณ 2000 จะใกล้เคียง 1ms
    // สำหรับ 100MHz HSE ค่าประมาณ 12000 จะใกล้เคียง 1ms
    for (volatile uint32_t i = 0; i < ms * 2000; i++) {
        __NOP(); // No Operation
    }
}
void buzzer_blink(void){
	GPIOC->ODR &= ~GPIO_ODR_OD6;
	Delay_ms(1000);
	GPIOC->ODR |= GPIO_ODR_OD6;
	Delay_ms(1000);
}
