#include "sound.h"
/* Observe service calls without opening an output device. */
static PcVoice voices[5];
static int loads, delays, fades, level, fade_frames, load_flags, fail_voice;
static int observed_pitch, pitch_frames;
static void capture_pitch(PcVoice *v, int target, unsigned frames) {
    if (v->state < 0)
        abort();
    observed_pitch = target;
    pitch_frames = (int)frames;
}
static PcVoice *capture_voice(const PcSoundRecord *record, unsigned key, int slot, int value,
                              int flags) {
    if (!record || ((key >> 20) & 15) != (record->kind & 15))
        abort();
    loads++;
    level = value;
    load_flags = flags;
    if (fail_voice)
        return NULL;
    int i = slot < 0 ? 4 : slot & 3;
    voices[i] = (PcVoice){.key = key, .state = i, .priority = record->priority};
    voices[i].move_pitch = capture_pitch;
    return &voices[i];
}
static PcVoice *capture_delay(int i, unsigned key, int value, int flags) {
    delays++;
    level = value;
    load_flags = flags;
    voices[i] = (PcVoice){.key = key, .state = i, .flags = 0x2000};
    return &voices[i];
}
static void capture_fade(PcVoice *v, int duration) {
    fades++;
    fade_frames = duration;
    if (duration == 0)
        v->state = -1;
}
static int capture_busy(const PcVoice *except) {
    for (int i = 0; i < 5; i++)
        if (voices[i].key && voices[i].state >= 0 && except != &voices[i] &&
            !(voices[i].flags & 0x3003))
            return 1;
    return 0;
}
static int moves, move_frames, moved_slot;
static void capture_gain(PcVoice *v, int frames) {
    moves++;
    move_frames = frames;
    moved_slot = v->state;
}
static PcSoundDriver observer(void) {
    return (PcSoundDriver){capture_voice, capture_fade, capture_delay, capture_busy, capture_gain};
}
static int check_sound(void) {
    const void *data = func_02006c0c("sound/ds_data_hed.sdat", 4, 0);
    PcSoundDriver d = observer();
    CHECK(data && card_length(data) == 2880 && !pc_sound_open(data, 2859, d));
    CHECK(!pc_sound_open(data, 2879, d));
    CHECK(pc_sound_open(data, 2880, d) && Sound_GetCurrentMusic() == -1);
    CHECK(!Sound_PlayEffect(205, -1, 0, 1) && !loads);
    for (int i = 0; i < 205; i++) {
        CHECK(Sound_PlayEffect(i, -1, 0, 1) == 5 && load_flags == 0x1401);
        CHECK((voices[4].key & 0x901ffff) == (0x9000000u | (unsigned)i));
    }
    CHECK(loads == 205 && voices[4].key == 0x93000cc);
    CHECK(Sound_GetStatus(204) == 3 && !Sound_GetStatus(203));
    CHECK(Sound_SetPitch(204, -30, 0, 0) && voices[4].pitch == -30 && observed_pitch == -30);
    CHECK(Sound_SetPitch(204, 70, 2, 1) && observed_pitch == 40 && pitch_frames == 2);
    CHECK(!Sound_SetPitch(203, 10, 1, 0));
    fail_voice = 1;
    CHECK(!Sound_PlayEffect(49, -1, 0, 1) && !Sound_PlayMusic(38, 0x800, 0, 0));
    fail_voice = 0;
    CHECK(Sound_PlayMusic(38, 1, -1, -1) == 4 && voices[3].key == 0x8100026 && level == 0);
    CHECK(Sound_GetCurrentMusic() == 38 && loads == 208 && !delays && !fades);
    CHECK(Sound_PlayMusic(38, 1, 0, 0) == 4 && loads == 208 && !fades);
    CHECK(Sound_PlayMusic(42, 1, -1, -1) == 3 && level == 30 && delays == 1 && fades == 1 &&
          fade_frames == 30);
    CHECK(Sound_GetCurrentMusic() == 42 && voices[2].key == 0x840002a);
    CHECK(pc_sound_select() == 3 && Sound_GetCurrentMusic() == 38);
    voices[3].state = -1;
    CHECK(pc_sound_select() == 2 && Sound_GetCurrentMusic() == 42);
    CHECK(Sound_SetVolume(42, 55, 4) && voices[2].gain == 55 && !moves);
    voices[4].state = -1; /* backend finished the last effect before shutdown */
    CHECK(!Sound_FadeOut(204, 0));
    pc_sound_close();
    CHECK(fades == 2 && Sound_GetCurrentMusic() == -1);
    CHECK(pc_sound_open(data, 2880, d));
    /* Use a packed class-3 handle. Unpacked 204 resolved to class 1 above. */
    CHECK(Sound_PlayMusic(38, 1, 0, 0) && Sound_PlayEffect(0xb3000cc, -1, 0, 1));
    CHECK(voices[4].key==0xb3000cc);
    voices[4].alias = 399;
    CHECK(Sound_SetVolume(399, 70, 12) && moves == 1 && move_frames == 12 && moved_slot == 4 &&
          voices[4].gain == 70);
    CHECK(Sound_SetVolume(0x8f00000, 11, 2) && voices[3].gain == 11 && moves == 2);
    CHECK(Sound_SetVolume(0x8f00001, 90, 7) && moves == 2);
    CHECK(Sound_SetVolume(0x8f00002, 91, 7) && moves == 3 && voices[4].gain == 91);
    CHECK(Sound_SetVolume(0x8f00004, 64, 6) && moves == 5);
    CHECK(!Sound_FadeOut(0x8f00006, 0) && !Sound_FadeOut(0x10000, 0));
    CHECK(Sound_FadeOut(0x8f00001, 0) && fades == 2);
    CHECK(Sound_FadeOut(399, 2) && fade_frames == 2 && fades == 3);
    CHECK(Sound_FadeOut(0x8f00003, 0) && voices[4].state < 0 && fades == 4);
    CHECK(!Sound_SetVolume(399, 19, 0));
    pc_sound_close();
    CHECK(fades == 5 && voices[3].state < 0);
    puts(
        "EUR SDAT: 205 IDs, load failure, repeat, fade, deferred selection and release OK (no output)");
    return 0;
}
