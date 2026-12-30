#include "sound.h"
#include "game/sound_playback.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
static struct {
    const PcSoundRecord *records;
    unsigned first, end;
    PcVoice *music[4];
    unsigned order[4];
    PcVoice *effects[24];
    int current, status;
    uint16_t flags; /* EUR gSound + 0x12 */
    uint16_t elapsed;
    PcSoundDriver driver;
} sound = {.current = -1};
static unsigned word(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (unsigned)p[3] << 24; }
/* EUR 02034d58. Offsets are relative to the body after the 20-byte header.
   Caller retains the archive and driver until close. */
int pc_sound_open(const void *data, size_t size, PcSoundDriver driver) {
    const uint8_t *h = data;
    if (sound.records || !h || size < 20 || word(h) != 0x130 || word(h + 4) > size - 20 ||
        !driver.load || !driver.defer || !driver.fade || !driver.busy_except || !driver.move_gain)
        return 0;
    unsigned first = h[8] | h[9] << 8, end = first + (h[10] | h[11] << 8);
    size_t offset = (size_t)word(h + 12) + word(h + 16);
    if (!end || end > 65536 || offset > word(h + 4) ||
        end > (word(h + 4) - offset) / sizeof(PcSoundRecord))
        return 0;
    sound.records = (const PcSoundRecord *)(h + 20 + offset);
    sound.first = first;
    sound.end = end;
    sound.driver = driver;
    sound.flags = 0xc000; /* 02034d58 enables both gates after initialization. */
    return 1;
}
void pc_sound_close(void) {
    sound.flags = 0;
    sound.elapsed = 0;
    for (int i = 0; i < 24; i++) {
        if (sound.effects[i] && sound.effects[i]->state >= 0)
            sound.driver.fade(sound.effects[i], 0);
        sound.effects[i] = NULL;
    }
    for (int i = 0; i < 4; i++) {
        PcVoice *v = sound.music[i];
        if (v && v->state >= 0)
            sound.driver.fade(v, 0);
        sound.music[i] = NULL;
    }
    sound.records = NULL;
    sound.current = -1;
    sound.status = 0;
}
/* 020351e8 counts blanks since 02035954. Requests between updates
 * compare against the raw halfword, before the update clamps it. */
void Sound_CountVBlank(void) {
    if (sound.flags & 0x8000) ++sound.elapsed;
}
void pc_sound_vblank(void) { Sound_CountVBlank(); }
uint16_t pc_sound_elapsed(void) {
    return sound.elapsed;
}
/* The resident mixer belongs to the window thread. Observer drivers
 * have no mixer, and hardware callbacks never issue control ticks. */
static void (*step_controls)(void);
void pc_sound_bind_controls(void (*step)(void)) { step_controls = step; }
void pc_sound_update(void) { Sound_UpdatePlaybackThunk(); }
void Sound_UpdatePlayback(void) {
    int ticks = sound.elapsed;
    sound.elapsed = 0;
    if (!(sound.flags & 0x8000)) return;
    if (!ticks) ticks = 1;
    if (ticks > 4) ticks = 4;
    if (step_controls) step_controls();
    for (int i = 0; i < 24; ++i) {
        PcVoice *v = sound.effects[i];
        if (v && v->state >= 0 && v->repeat_delay)
            v->repeat_delay = (int8_t)(v->repeat_delay - ticks);
    }
}
/* 02034a84. Duel callers pass numeric IDs or packed handles only. Never
   reinterpret a host address as the 32-bit handle on this interface. */
uint32_t Sound_NormaliseSoundId(unsigned id) {
    if (!sound.records) {
        fprintf(stderr, "Sound request %u requires an initialized SDAT driver\n", id);
        abort();
    }
    if ((id & 65535) >= sound.end)
        return 0;
    if (id & 0x8000000)
        return id;
    if (id > 65535)
        return 0;
    const PcSoundRecord *r = &sound.records[id];
    unsigned key = id | 0x8000000 | ((r->kind & 15) << 20);
    if (id >= sound.first)
        key |= (r->attr & 128) ? 0x3000000 : 0x1000000;
    return key;
}
int Sound_PlayEffect(int id, int slot, int value, int flags) {
    if (!(sound.flags & 0x4000))
        return 0;
    unsigned key = Sound_NormaliseSoundId(id);
    if (!key)
        return 0;
    PcVoice *v =
        sound.driver.load(&sound.records[key & 65535], key | 0x1000000, slot, value, flags | 0x1400);
    if (v) {
        if (v->state < 4 || v->state >= 28)
            abort();
        sound.effects[v->state - 4] = v;
    }
    return v ? v->state + 1 : 0;
}
/* EUR Sound_FindEntry uses a 16-bit ID or alias. Native callers keep
 * PcVoice pointers out of the integer ID interface. */
static PcVoice *find_voice(unsigned id) {
    if (id > 65535 && !(id & 0x8000000))
        return NULL;
    for (int i = 0; i < 28; ++i) {
        PcVoice *v = i < 4 ? sound.music[i] : sound.effects[i - 4];
        if (v && v->state >= 0 && ((uint16_t)v->key == (uint16_t)id || v->alias == (uint16_t)id))
            return v;
    }
    return NULL;
}
int Sound_GetStatus(int id) {
    PcVoice *v = find_voice(id);
    if (!v)
        return 0;
    unsigned flags = v->flags;
    if ((flags & 1) && !(flags & 0x400))
        return v->mode == 3 ? 0x40 : 0x20;
    if (flags & 0x2000)
        return 4;
    if (flags & 0x4000)
        return 8;
    if (flags & 0x800)
        return 1;
    return (flags & 0x400) ? 0x13 : 3;
}
int Sound_SetPitch(int id, int target, int frames, int relative) {
    PcVoice *v = find_voice(id);
    if (!v || ((v->key >> 20) & 15) == 4)
        return 0;
    if (relative)
        target = (int16_t)((unsigned)target + (unsigned)v->pitch);
    if (!frames) {
        v->pitch = (int16_t)target;
        if (v->flags & 0x6000)
            return 1;
    }
    if (!v->move_pitch || (unsigned)frames > UINT16_MAX) {
        fprintf(stderr, "Unsupported pitch request for voice %d\n", id);
        abort();
    }
    v->move_pitch(v, target, (unsigned)frames);
    return 1;
}
/* 0203724c */
int pc_sound_select(void) {
    int newest = -1, special = -1, count = 0, selected = -1, last = -1;
    for (int i = 0; i < 4; i++) {
        PcVoice *v = sound.music[i];
        if (!v)
            continue;
        if (v->state < 0) {
            sound.music[i] = NULL;
            continue;
        }
        last = i;
        count++;
        if (v->flags & 0x200)
            special = i | ((v->flags & 0x400) ? 128 : 0);
        else if (!(v->flags & 0x3003) && (selected < 0 || (int)sound.order[i] > newest)) {
            newest = (int)sound.order[i];
            selected = i;
        }
    }
    if (special >= 0 && (selected < 0 || !(special & 128)))
        selected = special & 15;
    if (selected < 0 && count == 1)
        selected = last;
    return sound.current = selected;
}
/* 02037b04 and Sound_GetCurrentMusic */
static PcVoice *current(void) {
    PcVoice *v = sound.current < 0 ? NULL : sound.music[sound.current];
    if (v && v->state < 0) {
        pc_sound_select();
        return sound.current < 0 ? NULL : sound.music[sound.current];
    }
    return v;
}
int Sound_GetCurrentMusic(void) {
    PcVoice *v = current();
    return v ? (int)(v->key & 65535) : -1;
}
/* Range order belongs to the entry, not the priority of its instrument.
 * Keep a dense ranking when a slot is reused. */
static void register_music(int slot, PcVoice *v) {
    unsigned ranks[4] = {0};
    for (int i = 0; i < 4; ++i) {
        if (i == slot || !sound.music[i] || sound.music[i]->state < 0) continue;
        ++ranks[slot];
        for (int j = 0; j < 4; ++j)
            if (j != slot && sound.music[j] && sound.music[j]->state >= 0 &&
                sound.order[j] < sound.order[i]) ++ranks[i];
    }
    for (int i = 0; i < 4; ++i) sound.order[i] = ranks[i];
    sound.music[slot] = v;
    sound.current = slot;
}
/* 02037414 */
static PcVoice *play(int id, int flags, int value, int fade, int options) {
    sound.status = 0;
    if (!(sound.flags & 0x4000))
        return NULL;
    if (options & 0x20)
        flags |= 0x600;
    if (id == INT_MIN)
        return NULL;
    unsigned key = Sound_NormaliseSoundId(id < 0 ? -id : id) & ~0x1000000u;
    if (!key)
        return NULL;
    if (fade < 0)
        fade = 30;
    if (value < 0)
        value = sound.current < 0 ? 0 : 30;
    pc_sound_select();
    int last, slot, count;
    for (int retry = 0;; retry++) {
        int special = -1, mask = 0;
        last = slot = -1;
        count = 0;
        for (int i = 0; i < 4; i++) {
            PcVoice *v = sound.music[i];
            if (!v)
                slot = i;
            else {
                if (v->key == key && !(v->flags & 0x3403) && id >= 0) {
                    sound.status = 0x80;
                    return v;
                }
                if (v->flags & 0x2000)
                    special = i;
                else if (!(v->flags & 0x1003)) {
                    mask |= 1 << i;
                    last = i;
                    count++;
                }
            }
        }
        if (!(options & 0x20) && special >= 0)
            slot = special;
        if (!retry && mask && !(flags & 0x800) && !(options & 0x80)) {
            int released = 0;
            for (int i = 0; i < 4; i++)
                if (mask & (1 << i)) {
                    PcVoice *v = sound.music[i];
                    sound.driver.fade(v, fade);
                    if (v->state < 0) {
                        sound.music[i] = NULL;
                        released = 1;
                    }
                }
            if (released)
                continue;
        }
        break;
    }
    if (count >= 2)
        last = sound.current;
    if ((options & 0x40) && slot >= 0)
        goto create_slot;
    if (slot >= 0 && last < 0)
        goto load_slot;
select_slot:
    if (sound.current < 0)
        slot = 0;
    else {
        if (flags & 0x2000) {
            if (slot >= 0)
                goto load_slot;
            flags &= ~0x2000;
        }
        if (slot < 0)
            return NULL;
    }
create_slot:
    if (!(options & 1))
        return NULL;
    PcVoice *v = sound.driver.defer(slot, key, value, flags);
    if (!v)
        return NULL;
    register_music(slot,v);
    sound.status = 2;
    return v;
load_slot:
    v = sound.driver.load(&sound.records[key & 65535], key, slot | 0x8000, value, flags);
    if (!v) {
        if (!(flags & 0x800) && sound.driver.busy_except(NULL)) {
            flags &= ~0x2000;
            goto select_slot;
        }
        return NULL;
    }
    register_music(slot,v);
    sound.status = 1;
    return v;
}
int Sound_GetMusicLink(int id, int link) {
    if (link < 0) {
        unsigned key = Sound_NormaliseSoundId(id);
        if (!(key & 0x1000000) && ((key >> 20) & 15) == 1)
            link = sound.records[key & 65535].partner;
    }
    return link == 255 ? -1 : link;
}

/* 02037378 and 02037780 */
int Sound_PlayMusic(int id, int flags, int value, int fade) {
    if (!(sound.flags & 0x8000))
        return 0;
    unsigned key = Sound_NormaliseSoundId(id);
    if (!key)
        return 0;
    int partner = Sound_GetMusicLink(key,-1);
    int link = partner >= 0 && !(flags & 0x8000);
    PcVoice *old = current();
    if (old && (old->flags & 0x200) && old->partner) {
        sound.driver.fade(old->partner, -1);
        old->partner = NULL;
    }
    PcVoice *v = play(id, flags, value, fade, 1 | (link && sound.current >= 0 ? 0x40 : 0));
    if (!v)
        return 0;
    if (link && !(sound.status & 0x80)) {
        PcVoice *q = play(-partner, 0x2601, value, fade, 0xa0);
        if (!q)
            return 0;
        v->flags |= 0x100;
        v->partner = q;
        q->flags |= 0x200;
        q->partner = v;
        v = q;
    }
    return v->state + 1;
}

/* EUR 020364c4, Sound_FindEntry and 02037dc0. Numeric handles identify
   a track or alias. Never recover pointers from a 32-bit operand.
   The backend owns stable slots until close, including released voices. */
static int control(unsigned id, int gain, int frames, int fade) {
    if (!sound.records)
        abort();
    unsigned mode = id - 0x8f00000u;
    if (fade && mode > 5 && mode < 16)
        return 0;
    if (id > 65535 && !(id & 0x8000000))
        return 0;
    int matched = mode <= 5;
    for (int i = 0; i < 28; i++) {
        PcVoice *v = i < 4 ? sound.music[i] : sound.effects[i - 4];
        if (!v || v->state < 0)
            continue;
        unsigned kind = (v->key >> 24) & 3, key = v->key & 65535;
        switch (mode) {
        case 0:
            if (fade ? kind != 0 : kind & 1)
                continue;
            break;
        case 1:
            if (kind != 1)
                continue;
            break;
        case 2:
            if (kind != 3)
                continue;
            break;
        case 3:
            if (!(kind & 1))
                continue;
            break;
        case 4:
            break;
        case 5:
            if (!(kind & 1))
                continue;
            if (key >= sound.end)
                abort();
            unsigned attr = sound.records[key].attr;
            if (fade ? (attr & 16) : !(attr & 128))
                continue;
            break;
        default:
            if (key != (uint16_t)id && v->alias != (uint16_t)id)
                continue;
        }
        matched = 1;
        if (fade)
            sound.driver.fade(v, frames);
        else {
            /* 02037d28 stores the requested gain even for deferred voices.
               Backend applies channel and master levels for its device. */
            v->gain = (uint8_t)gain;
            if (((v->key >> 20) & 15) == 5 || !(v->flags & 0x6000))
                sound.driver.move_gain(v, frames);
            if (mode > 5)
                break;
        }
    }
    return matched;
}
int Sound_FadeOut(unsigned id, int frames) { return control(id, 0, frames, 1); }
int Sound_SetVolume(int id, int gain, int frames) { return control(id, gain, frames, 0); }

int Sound_SetPan(int id, int pan, unsigned short frames) {
    PcVoice *v = find_voice(id);
    if (!v || pan < 0 || pan > 127) return 0;
    /* Only streams use Sound_FadeStreamPan. Other handles receive
     * the track offset immediately, even with a nonzero duration. */
    if (frames && ((v->key >> 20) & 15) == 4)
        Sound_StartRamp(&v->pan,pan,frames);
    else
        Sound_SetFaderValue(&v->pan,pan);
    return 1;
}

int Sound_SetTempo(int id, int ratio) {
    PcVoice *v = find_voice(id);
    if (!v || ((v->key >> 20) & 15) != 1) return 0;
    v->tempo = (uint16_t)ratio;
    return 1;
}

int Sound_SetTrackParams26And25(int id, int p26, int p25) {
    PcVoice *v = find_voice(id);
    if (!v || ((v->key >> 20) & 15) == 4) return 0;
    if (p26 >= 0) v->param26 = (uint8_t)p26;
    if (p25 >= 0) v->param25 = (uint8_t)p25;
    return 1;
}

int Sound_RequestPauseOrResume(int id, int mode, int down, int hold, int up) {
    unsigned group = (unsigned)id - 0x8f00000u;
    int changed = group <= 4;
    if (group > 4 && group < 16) return 0;
    PcVoice *one = group > 4 ? find_voice(id) : NULL;
    for (int i = 0; i < 28; i++) {
        PcVoice *v = i < 4 ? sound.music[i] : sound.effects[i-4];
        if (!v || v->state < 0 || (v->flags & 0x400)) continue;
        unsigned kind = (v->key >> 24) & 3;
        if (group == 0 ? kind & 1 : group == 1 ? kind != 1 :
            group == 2 ? kind != 3 : group == 3 ? !(kind & 1) :
            group == 4 ? 0 : v != one) continue;
        if (!(mode & 1) && !(v->flags & 0x2001)) continue;
        v->flags &= ~0x2001;
        if (mode & 1) v->flags |= down > 0 ? 0x2000 : 1;
        v->pause_frames = (uint16_t)((mode & 1) ? down : up);
        v->hold_frames = (uint16_t)hold;
        v->pause_target = (mode & 1) ? 0 : 127;
        v->mode = (mode & 1) ? (down > 0 ? 1 : 3) : 0;
        if (!v->pause_frames) v->pause_gain = v->pause_target;
        changed = 1;
    }
    return changed;
}

const PcSoundRecord *pc_sound_record(unsigned key) {
    unsigned index = key & 65535;
    return sound.records && index < sound.end ? sound.records + index : NULL;
}
