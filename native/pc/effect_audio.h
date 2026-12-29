#pragma once
#include "sound.h"

/* SSEQ, SSAR and planar PCM8 STRM. Borrow the SDAT until detach. */
enum { PC_EFFECT_HZ = 22050 };
int pc_effect_attach(const void *sdat, size_t length);
void pc_effect_detach(void);
int pc_capture_active(void);
PcSoundDriver pc_effect_driver(void);
size_t pc_effect_mix(int16_t *mono, size_t count);
int Sound_SetCaptureEffect(int id);
size_t pc_audio_stereo(int16_t *output, size_t frames);
void pc_audio_silent_tick(void);
/* Full sequencer for the game. pc_effect_driver retains the single-wave API. */
PcSoundDriver pc_audio_driver(void);
unsigned pc_audio_errors(void);
void pc_audio_master(unsigned level, int mono);
int Sound_GetStreamShortageLevel(void);
int Sound_GetPendingWork(void);
unsigned pc_stream_milliseconds(unsigned slot);
void NNS_SndCaptureStopEffect(void);
/* Validate resident resources without issuing playback commands. */
typedef struct { unsigned sequences, simple, compound, streams, unavailable; } PcAudioInventory;
PcAudioInventory pc_audio_inventory(void);
