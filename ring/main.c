#include <avr/io.h>
#include <util/delay.h>

// #define DEBUG_EN

#define ZC_DEBOUNCE 31		   // 31: 8ms
#define TRIAC_ALARM_LIMIT 3125 // 3125: 800ms

#define ZC_TIME (1000 / (2 * 50))
#define ZC_ON (150 /* ms */ / ZC_TIME)
#define ZC_OFF (2000 /* ms */ / ZC_TIME)
#define ZC_PRE (100 /* ms */ / ZC_TIME)

#define TRIAC_ON() PORTB &= ~(1 << PB2)
#define TRIAC_OFF() PORTB |= (1 << PB2)

int main(void)
{
	DDRB = (1 << PB2); // TRIAC
#ifdef DEBUG_EN
	DDRB |= (1 << PB1); // debug ZC
#endif
	// PB0 - ZC sense

	TRIAC_OFF();

	TCCR0A = 0;
	TCCR0B = 4; // 1 MHz /256

	uint8_t zc_pin_prev = 0, on_off_phase = 0;
	uint16_t tim_prev = 0, zc_debounce = 0,
			 cnt_zc_off = ZC_PRE, cnt_zc_on = 0,
			 zc_alarm_cnt = 0;

	while(1)
	{
		uint16_t tim_val = TCNT0;
		uint16_t cnt_diff = tim_val >= tim_prev ? tim_val - tim_prev : 0xFFFF - tim_prev + tim_val;
		tim_prev = tim_val;

		if(zc_debounce < ZC_DEBOUNCE)
		{
			zc_debounce += cnt_diff;
			if(zc_debounce >= ZC_DEBOUNCE)
			{
				zc_debounce = ZC_DEBOUNCE;
				zc_pin_prev = PINB & (1 << PB0);
			}
		}
		else
		{
			if(zc_pin_prev != (PINB & (1 << PB0)))
			{
				zc_debounce = 0;

				if(on_off_phase == 0)
				{
					if(cnt_zc_off > 0) cnt_zc_off--;
					if(!cnt_zc_off)
					{
						on_off_phase = 1;
						cnt_zc_on = ZC_ON;
						zc_alarm_cnt = TRIAC_ALARM_LIMIT;
						TRIAC_ON();
					}
				}
				else
				{
					if(cnt_zc_on > 0) cnt_zc_on--;
					if(!cnt_zc_on)
					{
						on_off_phase = 0;
						cnt_zc_off = ZC_OFF;
						TRIAC_OFF();
					}
				}
#ifdef DEBUG_EN
				static uint8_t prev = 0;
				if(prev)
					PORTB |= (1 << PB1);
				else
					PORTB &= ~(1 << PB1);
				prev = !prev;
#endif
			}
		}
		if(on_off_phase)
		{
			if(zc_alarm_cnt >= cnt_diff) zc_alarm_cnt -= cnt_diff;
			if(zc_alarm_cnt == 0) TRIAC_OFF();
		}
	}

	return 0;
}

// static void delay_ms(uint16_t delay)
// {
// 	for(volatile uint16_t i = 0; i < 32 * delay; i++)
// 		asm("nop");
// }