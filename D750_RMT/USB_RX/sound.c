#include "sound.h"
#include "stm32f10x.h"

#define SZ 16

static struct
{
	uint16_t freq;
	uint16_t len_ms;
} playback_notes[SZ];

static uint16_t ptr_pop = 0, ptr_push = 0;
static uint32_t dly_timer = 0;

const uint16_t freq_arr[12 * 5] = {
	131, 139, 148, 156, 165, 175, 185, 196, 207, 220, 233, 247,
	262, 277, 294, 311, 330, 349, 370, 392, 415, 440, 466, 494,
	523, 554, 587, 622, 659, 698, 740, 784, 830, 880, 932, 988,
	1046, 1109, 1174, 1244, 1318, 1397, 1480, 1568, 1661, 1720, 1865, 1975,
	2093, 2217, 2349, 2489, 2637, 2794, 2960, 3136, 3332, 3440, 3729, 3951};

void sound_init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);

	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
	TIM_OCInitTypeDef TIM_OCInitStructure;
	TIM_TimeBaseStructure.TIM_Period = 1000000 / 2000 - 1;
	TIM_TimeBaseStructure.TIM_Prescaler = 72 - 1;
	TIM_TimeBaseStructure.TIM_ClockDivision = 0;
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM1, &TIM_TimeBaseStructure);

	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_OutputNState = TIM_OutputNState_Enable;
	TIM_OCInitStructure.TIM_Pulse = TIM1->ARR / 2;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OCInitStructure.TIM_OCNPolarity = TIM_OCNPolarity_High;
	TIM_OCInitStructure.TIM_OCIdleState = TIM_OCIdleState_Reset;
	TIM_OCInitStructure.TIM_OCNIdleState = TIM_OCNIdleState_Reset;
	TIM_OC1Init(TIM1, &TIM_OCInitStructure);

	TIM_OC1PreloadConfig(TIM1, TIM_OCPreload_Enable);
	TIM_ARRPreloadConfig(TIM1, ENABLE);
	TIM_Cmd(TIM1, ENABLE);
	TIM_CtrlPWMOutputs(TIM1, ENABLE);

	TIM_CCxNCmd(TIM1, TIM_Channel_1, TIM_CCxN_Disable);
}

void sound_poll(uint32_t diff_ms)
{
	if(dly_timer != 0)
	{
		dly_timer = dly_timer <= diff_ms ? 0 : dly_timer - diff_ms;
		if(dly_timer == 0) TIM_CCxNCmd(TIM1, TIM_Channel_1, TIM_CCxN_Disable);
	}

	if(ptr_push != ptr_pop && dly_timer == 0)
	{
		TIM1->ARR = 1000000 / playback_notes[ptr_pop].freq - 1;
		TIM1->CCR1 = TIM1->ARR / 2;
		TIM_CCxNCmd(TIM1, TIM_Channel_1, TIM_CCxN_Enable);
		dly_timer = playback_notes[ptr_pop].len_ms;
		ptr_pop = (ptr_pop + 1) % SZ;
	}
}

void sound_add_note(uint16_t note_idx, uint16_t len_ms)
{
	if(note_idx > sizeof(freq_arr) / sizeof(freq_arr[0])) return;
	playback_notes[ptr_push].freq = freq_arr[note_idx];
	playback_notes[ptr_push].len_ms = len_ms;
	ptr_push = (ptr_push + 1) % SZ;
}