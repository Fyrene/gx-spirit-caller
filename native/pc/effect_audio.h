#pragma once
#include "sound.h"

/* One-shot SSAR and planar PCM8 STRM. Borrow the SDAT until detach. */
enum { PC_EFFECT_HZ = 22050 };
int pc_effect_attach(const void *sdat, size_t length);
void pc_effect_detach(void);
int pc_capture_active(void);
PcSoundDriver pc_effect_driver(void);
size_t pc_effect_mix(int16_t *mono, size_t count);
int Sound_SetCaptureEffect(int id);
size_t pc_audio_stereo(int16_t *output, size_t frames);
void pc_audio_silent_tick(void);
