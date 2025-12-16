#include "rfm75.h"
#include "stm32f10x.h"

void rfm75_hal_hw_init_1(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7; // A6 - IRQ
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_10;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	CS_H;
	CE_DEACT;

	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM14, ENABLE);

	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseStructure.TIM_Prescaler = 42 - 1;
	TIM_TimeBaseStructure.TIM_Period = RFM75_CFG_DELAY_US; // us
	TIM_TimeBaseStructure.TIM_ClockDivision = 0;
	TIM_TimeBaseStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM14, &TIM_TimeBaseStructure); // 42 MHz clocking
	TIM_SelectOnePulseMode(TIM14, TIM_OPMode_Single);
	TIM_Cmd(TIM14, ENABLE);
}

void rfm75_hal_hw_init_2(void)
{
	EXTI_InitTypeDef EXTI_InitStructure = {0};
	EXTI_InitStructure.EXTI_Line = EXTI_Line6;
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
	EXTI_Init(&EXTI_InitStructure);

	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
	NVIC_InitTypeDef NVIC_InitStructure = {0};
	NVIC_InitStructure.NVIC_IRQChannel = EXTI9_5_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

	EXTI_ClearITPendingBit(EXTI_Line6);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource6);
}

bool rfm75_delay_expired(void) { return TIM14->CNT == 0; }

void rfm75_delay_tx(void)
{
	while(TIM14->CNT != 0)
		rfm75_poll_irq();

	TIM_Cmd(TIM14, DISABLE);
	TIM_SetCounter(TIM14, 1);
	TIM_Cmd(TIM14, ENABLE);
}

void rfm75_delay_trigger(void)
{
	TIM_Cmd(TIM14, DISABLE);
	TIM_SetCounter(TIM14, 1);
	TIM_Cmd(TIM14, ENABLE);
}

void EXTI9_5_IRQHandler(void)
{
	if(EXTI_GetITStatus(EXTI_Line6) == SET)
	{
		EXTI_ClearITPendingBit(EXTI_Line6);
		rfm75_interrupt();
	}
}
