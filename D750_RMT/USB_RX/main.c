#include "rfm75.h"
#include "sound.h"
#include "stm32f10x.h"
#include "stm32f10x_it.h"
#include "usb_istr.h"
#include "usb_lib.h"
#include "usb_prop.h"
#include "usb_pwr.h"
#include <stdbool.h>

volatile uint32_t sys_timer_ms = 0;

static uint8_t ep_tx = 0;
static volatile uint32_t wait_timer = 0, action_dly_timer = 0, dly_val = 0;
static uint8_t mouse_buf[4] = {0, 0, 0, 0};

const struct
{
	int8_t x;
	int8_t y;
	bool l_btn;
	bool r_btn;
	uint32_t delay;
} actions[] = {
	{-100, 100, 0, 0, 0},
	{-100, 100, 0, 0, 0},
	{-100, 100, 0, 0, 0},
	{-100, 100, 0, 0, 0},
	{-100, 100, 0, 0, 0},
	{-100, 100, 0, 0, 0},
	{-100, 100, 0, 0, 0},
	{-100, 100, 0, 0, 0},
	{-100, 100, 0, 0, 0},
	{-100, 100, 0, 0, 0},
	{-100, 100, 0, 0, 0},
	{-100, 100, 0, 0, 0},
	{-100, 100, 0, 0, 0},
	{-100, 100, 0, 0, 0},
	{-100, 100, 0, 0, 0},
	{-100, 100, 0, 0, 0},
	{-100, 100, 0, 0, 0},
	{-100, 100, 0, 0, 0},
	{-100, 100, 0, 0, 0},
	{-100, 100, 0, 0, 0},
	{-100, 100, 0, 0, 0},
	{-100, 100, 0, 0, 0},
	{-100, 100, 0, 0, 0},
	{-100, 100, 0, 0, 50},

	{100, -40, 0, 0, 10},
	{100, -30, 0, 0, 10},
	{55, 0, 0, 0, 10},

	{0, 0, 1, 0, 50},
	{0, 0, 0, 0, 50},
};

static struct
{
	bool act;
	uint32_t ptr;
} playback = {0};

void SysTick_Handler(void)
{
	sys_timer_ms++;
	if(action_dly_timer != 0) action_dly_timer--;
	if(wait_timer != 0) wait_timer--;
}

void delay_ms(uint32_t time)
{
	wait_timer = time;
	while(wait_timer != 0)
		asm("nop");
}

static void start_gest(void)
{
	if(bDeviceState == CONFIGURED && !playback.act)
	{
		sound_add_note(OCTAVE * 4 + F, 50);
		playback.act = true;
		playback.ptr = 0;
	}
	else
	{
		sound_add_note(OCTAVE * 4 + Dd, 100);
		sound_add_note(OCTAVE * 4 + D, 100);
	}
}

int main(void)
{
	// RCC Init
	RCC_DeInit();
	RCC_HSEConfig(RCC_HSE_ON);
	ErrorStatus HSEStartUpStatus = RCC_WaitForHSEStartUp();
	if(HSEStartUpStatus == SUCCESS)
	{
		// Enable Prefetch Buffer
		FLASH_PrefetchBufferCmd(FLASH_PrefetchBuffer_Enable);
		// Flash 2 wait state
		FLASH_SetLatency(FLASH_Latency_2);

		// HCLK = SYSCLK
		RCC_HCLKConfig(RCC_SYSCLK_Div1);
		// PCLK2 = HCLK
		RCC_PCLK2Config(RCC_HCLK_Div1);
		// PCLK1 = HCLK /2
		RCC_PCLK1Config(RCC_HCLK_Div2);
		// ADC Clock
		RCC_ADCCLKConfig(RCC_PCLK2_Div8);
		// PLL Clock
		RCC_PLLConfig(RCC_PLLSource_HSE_Div1, RCC_PLLMul_9); // 9

		RCC_PLLCmd(ENABLE);
		while(RCC_GetFlagStatus(RCC_FLAG_PLLRDY) == RESET)
			;

		RCC_SYSCLKConfig(RCC_SYSCLKSource_PLLCLK);
		while(RCC_GetSYSCLKSource() != 0x08)
			;
	}

	SysTick_Config(72000);

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE);

	AFIO->MAPR |= AFIO_MAPR_SWJ_CFG_JTAGDISABLE;

	RCC_USBCLKConfig(RCC_USBCLKSource_PLLCLK_1Div5);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USB, ENABLE);

	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);

	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = USB_LP_CAN1_RX0_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	USB_Init();
	rfm75_init();

	sound_init();

	sound_add_note(OCTAVE * 3 + F, 100);
	sound_add_note(OCTAVE * 3 + A, 100);
	sound_add_note(OCTAVE * 4 + C, 100);

	while(1)
	{
		static uint32_t prev_t = 0;
		uint32_t diff_ms = sys_timer_ms - prev_t;
		prev_t = sys_timer_ms;

		rfm75_poll(diff_ms);
		sound_poll(diff_ms);

		// static uint32_t poll_cnt = 0;
		// poll_cnt += diff_ms;
		// if(poll_cnt >= 300)
		// {
		// 	poll_cnt = 0;
		// 	if(rfm75_is_delayed() == false) rfm75_tx(0, (uint8_t[]){1}, 1);
		// }
		if(GPIOB->IDR & (1 << 12))
		{
			start_gest();
		}

		if(bDeviceState == CONFIGURED)
		{
			if(playback.act)
			{
				if(!ep_tx && action_dly_timer == 0)
				{
					mouse_buf[0] = (actions[playback.ptr].l_btn ? 1 : 0) |
								   (actions[playback.ptr].r_btn ? 2 : 0);
					mouse_buf[1] = actions[playback.ptr].x;
					mouse_buf[2] = actions[playback.ptr].y;
					dly_val = actions[playback.ptr].delay;
					USB_SIL_Write(EP1_IN, mouse_buf, 4);
					SetEPTxValid(ENDP1); // Enable endpoint for transmission

					ep_tx = true;
					if(++playback.ptr >= sizeof(actions) / sizeof(actions[0]))
					{
						playback.act = false;
						playback.ptr = 0;
					}
				}
			}
		}
		else
		{
			EP1_IN_Callback();
		}
	}
}

void EP1_IN_Callback(void)
{
	ep_tx = 0;
	action_dly_timer = dly_val;
}

uint32_t tx_sts[2] = {0};
void rfm75_tx_fail(uint8_t lost, uint8_t rt) { tx_sts[1]++; }
void rfm75_tx_done(void) { tx_sts[0]++; }

void rfm75_process_data(uint8_t dev_idx, const uint8_t *data, uint8_t data_len)
{
	start_gest();
}