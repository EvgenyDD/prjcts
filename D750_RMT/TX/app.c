#include "air_protocol.h"
#include "debounce.h"
#include "platform.h"
#include "prof.h"
#include "ret_mem.h"
#include "rfm75.h"
#include <string.h>

// #define SYSTICK_IN_US (168000000 / 1000000)
#define SYSTICK_IN_MS (168000000 / 1000)

#define NODE_HEAD 0

bool g_stay_in_boot = false;
uint32_t g_uid[3];
volatile uint32_t system_time_ms = 0;

static int32_t prev_systick = 0;
static debounce_t btn[4][3];
static uint32_t to_without_press = 0;
static bool btn_pwr_off_long_press = false;

static airproto_head_sts_t head_last_rpt = {0};

bool txed = false;

void delay_ms(volatile uint32_t delay_ms)
{
	volatile uint32_t start = 0;
	int32_t mark_prev = 0;
	prof_mark(&mark_prev);
	const uint32_t time_limit = delay_ms * SYSTICK_IN_MS;
	for(;;)
	{
		start += (uint32_t)prof_mark(&mark_prev);
		if(start >= time_limit)
			return;
	}
}

void main(void)
{
	RCC->AHB1ENR |= RCC_AHB1ENR_CRCEN;

	platform_get_uid(g_uid);

	prof_init();

	platform_init();

	for(uint32_t i = 0; i < 4; i++)
		for(uint32_t k = 0; k < 3; k++)
			debounce_init(&btn[i][k], 2000);

	rfm75_init();

	for(;;)
	{
		uint32_t time_diff_systick = (uint32_t)prof_mark(&prev_systick);

		static uint32_t /*remain_systick_us_prev = 0,*/ remain_systick_ms_prev = 0;
		// uint32_t diff_us = (time_diff_systick + remain_systick_us_prev) / (SYSTICK_IN_US);
		// remain_systick_us_prev = (time_diff_systick + remain_systick_us_prev) % SYSTICK_IN_US;

		uint32_t diff_ms = (time_diff_systick + remain_systick_ms_prev) / (SYSTICK_IN_MS);
		remain_systick_ms_prev = (time_diff_systick + remain_systick_ms_prev) % SYSTICK_IN_MS;

		system_time_ms += diff_ms;
		platform_watchdog_reset();

		rfm75_poll(diff_ms);
		// BUTTONS_POLL();

		// self-off control
		to_without_press += diff_ms;
		for(uint32_t i = 0; i < 4; i++)
			for(uint32_t k = 0; k < 3; k++)
				if(btn[i][k].state)
				{
					to_without_press = 0;
				}
		////// if(pwr_is_charging()) to_without_press = 0; // don't work ok

		if(txed == false)
		{
			if(rfm75_is_delayed() == false)
			{
				rfm75_tx(0, (uint8_t[]){AIRPROTO_CMD_POLL}, 1);
				txed = true;
			}
		}
	}
}

uint32_t tx_sts[2] = {0};
void rfm75_tx_fail(uint8_t lost, uint8_t rt)
{
	tx_sts[1]++;
	txed = false;
}
void rfm75_tx_done(void) { tx_sts[0]++; }

void rfm75_process_data(uint8_t dev_idx, const uint8_t *data, uint8_t data_len)
{
	switch(data[0])
	{
	case AIRPROTO_CMD_POLL:
	default: break;

	case AIRPROTO_CMD_REBOOT: platform_reset_jump_ldr_app(); break;

	case AIRPROTO_CMD_DEBUG:
		break;

	case AIRPROTO_CMD_STS:
		break;
	}
}