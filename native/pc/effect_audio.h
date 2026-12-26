#pragma once
#include "sound.h"

/* Non-looping one-shot SSAR records. Borrow the SDAT until detach. */
enum { PC_EFFECT_HZ = 22050 };
int pc_effect_attach(const void *sdat, size_t length);
void pc_effect_detach(void);
PcSoundDriver pc_effect_driver(void);
size_t pc_effect_mix(int16_t *mono, size_t count);
