#pragma once
#include <stdint.h>
#include <stddef.h>
/* ds_data_hed records stay byte-addressable. No pointers in this file format. */
typedef struct {
    uint8_t priority, kind, index[2], bank[2], partner, attr, limit, variants, reserved[2];
} PcSoundRecord;
_Static_assert(sizeof(PcSoundRecord) == 12, "SDAT control record");
typedef struct PcVoice {
    uint32_t key;
    uint16_t flags;
    int8_t state, priority;
    struct PcVoice *partner;
    uint16_t alias;
    uint8_t gain;
    uint8_t mode;
    int16_t pitch;
    int8_t repeat_delay;
    void (*move_pitch)(struct PcVoice *, int target, unsigned frames);
} PcVoice;
/* Backend owns the playback resources. Slots 0..3 are music, 4..27 effects.
   A failed load returns NULL. A released voice has negative state. */
typedef struct {
    PcVoice *(*load)(const PcSoundRecord *, uint32_t, int, int, int);
    void (*fade)(PcVoice *, int);
    PcVoice *(*defer)(int, uint32_t, int, int);
    int (*busy_except)(const PcVoice *);
    void (*move_gain)(PcVoice *, int);
} PcSoundDriver;
int pc_sound_open(const void *, size_t, PcSoundDriver);
void pc_sound_close(void);
void pc_sound_vblank(void);
void pc_sound_update(void);
uint16_t pc_sound_elapsed(void);
int pc_sound_select(void);
int Sound_GetCurrentMusic(void);
int Sound_PlayMusic(int, int, int, int);
int Sound_PlayEffect(int, int, int, int);
int Sound_FadeOut(unsigned id, int frames);
int Sound_SetVolume(int id, int gain, int frames);
int Sound_GetStatus(int id);
int Sound_SetPitch(int id, int target, int frames, int relative);
