#ifndef SOUND_H__
#define SOUND_H__

#include <stdint.h>

enum
{
	C = 0,
	Cd,
	D,
	Dd,
	E,
	F,
	Fd,
	G,
	Gd,
	A,
	B,
	H
};

#define OCTAVE 12

void sound_init(void);
void sound_poll(uint32_t diff_ms);

void sound_add_note(uint16_t note_idx, uint16_t len_ms);

#endif // SOUND_H__