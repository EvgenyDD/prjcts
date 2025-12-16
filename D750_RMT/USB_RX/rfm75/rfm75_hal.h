#ifndef RFM75_HAL_H__
#define RFM75_HAL_H__

#include "hw_config.h"
#include <stdbool.h>

#define CS_H                                 \
	for(volatile uint32_t i = 0; i < 8; i++) \
		asm("nop");                          \
	GPIOB->BSRR = (1 << 10);                 \
	for(volatile uint32_t i = 0; i < 8; i++) \
		asm("nop");

#define CS_L                                 \
	GPIOB->BRR = (1 << 10);                  \
	for(volatile uint32_t i = 0; i < 8; i++) \
		asm("nop");

#define CE_ACT GPIOA->BSRR = (1 << 5)
#define CE_DEACT GPIOA->BRR = (1 << 5)

#define SCK_H GPIOB->BSRR = (1 << 2)
#define SCK_L GPIOB->BRR = (1 << 2)
#define MOSI_H GPIOB->BSRR = (1 << 1)
#define MOSI_L GPIOB->BRR = (1 << 1)
#define MISO_GET() (GPIOA->IDR & (1 << 7))

void EXTI9_5_IRQHandler(void);

void rfm75_hal_hw_init_1(void);
void rfm75_hal_hw_init_2(void);

void rfm75_delay_tx(void);
void rfm75_delay_trigger(void);
bool rfm75_delay_expired(void);

#endif // RFM75_HAL_H__