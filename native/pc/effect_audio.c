#include "effect_audio.h"
#include "game/sound_playback.h"
#include "game/sound_commands.h"
#include "game/sequence_player.h"
#include <nnsys/snd.h>
extern const short gSndVolumeTenthDb[128];
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { const uint8_t *p; size_t n; } Span;
static Span archive, info, fat;
CategoryVolume gSoundCategoryVolumes[3];
static void update_controls(void);

/* 020379f8 stores the signed halfword only after start succeeds.
 * 0208aec8 selects the full-width callback mode before that attempt.
 * The window thread owns the interleaved buffer and the filter state. */
static int16_t reverb = -1, capture = -1;
static int capture_mode = -1, history[24][2];
/* NNSi_SndCaptureStart rounds the divider for the 32000 Hz request
 * from 523 to 512. Only the resulting rate matters to this filter.
 * A host sample spans CAPTURE_NUM / HOST_SCALE capture periods. */
enum {
    CAPTURE_FRAMES = 0x3000 / (2 * 2 * sizeof(int16_t)),
    CAPTURE_NUM = 16756991,
    HOST_SCALE = PC_EFFECT_HZ * 512
};
_Static_assert(HOST_SCALE <= CAPTURE_NUM && 2*HOST_SCALE >= CAPTURE_NUM,
               "fractional delay taps require one to 24 samples");
static unsigned capture_pos;
static uint64_t capture_phase;
static int capturing;
int pc_capture_active(void) {
    return capturing || reverb >= 0;
}
int Sound_SetCaptureEffect(int id) {
    if (!archive.p || reverb >= 0)
        return 0;
    if (capture_mode != id) {
        memset(history, 0, sizeof history);
        capture_mode = id;
    }
    if (capture < 0) capture_pos = capture_phase = 0;
    capturing = 1;
    capture = (int16_t)id;
    return 1;
}
void NNS_SndCaptureStopEffect(void) {
    capturing = 0;
    capture_pos = capture_phase = 0;
    capture_mode = capture = -1;
    memset(history,0,sizeof history);
}
static unsigned le16(const uint8_t *p) { return p[0] | p[1] << 8; }
static unsigned le32(const uint8_t *p) { return le16(p) | (le16(p+2) << 16); }
static Span part(Span s, size_t at, size_t n) {
    return s.p && at <= s.n && n <= s.n-at ? (Span){s.p+at,n} : (Span){0};
}

int pc_effect_attach(const void *data, size_t length) {
    Span s = {data, length};
    if (archive.p || !data || length < 64 || memcmp(data,"SDAT",4) ||
        le32(s.p+8) != length)
        return 0;
    Span i = part(s, le32(s.p+24), le32(s.p+28));
    Span f = part(s, le32(s.p+32), le32(s.p+36));
    if (i.n < 40 || memcmp(i.p,"INFO",4) || f.n < 12 || memcmp(f.p,"FAT ",4) ||
        le32(f.p+8) > (f.n-12)/16)
        return 0;
    pc_sound_bind_controls(update_controls);
    for (unsigned j = 0; j < 3; j++) Sound_SetFaderValue(&gSoundCategoryVolumes[j].ramp,127);
    Sound_SetRandomSeed(1);
    archive = s;
    info = i;
    fat = f;
    return 1;
}

static Span record(unsigned kind, unsigned index, size_t length) {
    if (!info.p || kind >= 8)
        return (Span){0};
    unsigned off = le32(info.p+8+4*kind);
    Span table = part(info, off, 4);
    if (!off || !table.p || index >= le32(table.p) || index >= (info.n-off-4)/4)
        return (Span){0};
    unsigned pos = le32(table.p+4+4*index);
    return pos ? part(info,pos,length) : (Span){0};
}

static Span file(unsigned id, const char *tag) {
    if (!fat.p || id >= le32(fat.p+8))
        return (Span){0};
    const uint8_t *row = fat.p+12+16*id;
    Span s = part(archive,le32(row),le32(row+4));
    const char *chunk = !strcmp(tag, "STRM") ? "HEAD" : "DATA";
    if (s.n < 24 || memcmp(s.p,tag,4) || le32(s.p+8) != s.n || memcmp(s.p+16,chunk,4))
        return (Span){0};
    return s;
}

typedef struct {
    PcVoice voice;
    Span adpcm;
    struct Sequence *sequence;
    size_t cursor;
    int sample, index;
    unsigned volume, separate_pan;
    double position, gain, pitch;
    SndFader fader;
    SoundRamp pitch_ramp, stream_gain;
    int stop, duck, streaming;
    unsigned age;
    int requested_slot;
} Effect;
/* 0203694c reserves entries 20..27 for kind 4. The resident
 * one-shot driver handles ungrouped records in entries 4..19. */
enum { EFFECT_COUNT = 16 };
static Effect pool[EFFECT_COUNT];
static unsigned ducks;
static void release_voice(Effect *e);
static void lower_channel_priority(struct Sequence *seq);


static int active_effect(const Effect *e) {
    return (e->adpcm.p || e->sequence) && e->voice.state >= 0;
}

static int occupied(const Effect *e) {
    return (e->streaming || e->adpcm.p || e->sequence) && e->voice.state >= 0;
}
static int effect_slot(Effect **entries, int capacity, const PcSoundRecord *r, unsigned key, int slot, int flags) {
    if (slot < -1 || slot >= capacity) return -1;
    unsigned limit = flags & 31;
    if (limit <= 1) limit = (r->limit & 15) + 1;
    int vacant = -1, same = -1, oldest = -1;
    unsigned count = 0;
    /* 0203694c pins a single voice. Larger limits count all occupants
     * of the requested slot but only replace a matching ID at the limit. */
    int pinned = slot >= 0 && limit == 1;
    for (int i = 0; !pinned && i < capacity; ++i) {
        const Effect *e = entries[i];
        if (!occupied(e)) {
            vacant = i;
            continue;
        }
        if (oldest < 0 || e->age < entries[oldest]->age) oldest = i;
        if (e->requested_slot != slot || (e->voice.flags & 0x3003)) continue;
        int matches = (uint16_t)e->voice.key == (uint16_t)key;
        if (slot >= 0 || matches) ++count;
        if (!matches) continue;
        if (same < 0 || e->age < entries[same]->age) same = i;
    }
    /* No matching victim at a full explicit slot would dereference
     * a null best pointer in the original. Refuse without eviction. */
    int pick = pinned ? slot : count >= limit ? same :
               vacant >= 0 ? vacant : same >= 0 ? same : oldest;
    if (pick < 0 || !occupied(entries[pick])) return pick;
    /* 020366b0 compares record priorities, independently of age. */
    return (r->priority & 127) >= (entries[pick]->voice.priority & 127) ? pick : -1;
}

static void pitch(PcVoice *, int, unsigned);

/* 02036c6c orders both the pool and each ID by insertion. Compact
 * surviving ranks on reuse so that releases cannot cause wraparound. */
static PcVoice *install_effect(Effect fresh, const PcSoundRecord *r, unsigned key, int slot, int flags) {
    Effect *entries[EFFECT_COUNT];
    for (int j = 0; j < EFFECT_COUNT; ++j) entries[j] = pool+j;
    int i = effect_slot(entries,EFFECT_COUNT,r,key,slot,flags);
    if (i < 0) return NULL;
    /* 020353cc only counts other pending starts for this key. */
    unsigned pending = 0;
    for (int j = 0; j < EFFECT_COUNT; ++j)
        if (j != i && active_effect(&pool[j]) && pool[j].voice.key == key &&
            (pool[j].voice.flags & 0x4000))
            ++pending;
    if (pending > (r->limit & 15u)) return NULL;
    /* 02036d7c releases a different key before testing the old delay. */
    const Effect *old = &pool[i];
    if (active_effect(old) && old->voice.key == key &&
        old->voice.repeat_delay > pc_sound_elapsed())
        return NULL;
    unsigned ranks[EFFECT_COUNT] = {0};
    fresh.age = 1;
    fresh.requested_slot = slot;
    for (int j = 0; j < EFFECT_COUNT; ++j) {
        if (j == i || !active_effect(&pool[j])) continue;
        ++fresh.age;
        ranks[j] = 1;
        for (int k = 0; k < EFFECT_COUNT; ++k)
            if (k != i && active_effect(&pool[k]) && pool[k].age < pool[j].age)
                ++ranks[j];
    }
    for (int j = 0; j < EFFECT_COUNT; ++j) pool[j].age = ranks[j];
    fresh.voice = (PcVoice){.state=i+4,.key=key,.priority=r->priority,.flags=0x4000,
                            .repeat_delay=2*(r->attr & 15),
                            .gain=127,.tempo=256,.pan={64<<8,64<<8,0,0},.pause_gain=127,.move_pitch=pitch,.alias=65535};
    fresh.gain = 127;
    if (active_effect(&pool[i])) release_voice(&pool[i]);
    fresh.separate_pan = r->attr & 0x40;
    fresh.duck = r->kind >> 4;
    if (fresh.duck) {
        ++ducks;
        Sound_FadeGlobalVolume(0,((15-fresh.duck)*127)>>4,8);
    }
    pool[i] = fresh;
    return &pool[i].voice;
}

/* Accept only a single instrument at its root pitch, full velocity,
 * zero gate, end. More complex sequences need a separate sequencer. */
static int resolve(const PcSoundRecord *r, Effect *out) {
    if ((r->kind & 15) != 3 || r->partner != 0)
        return 0;
    unsigned bank_id = le16(r->bank);
    Span arc = record(1, le16(r->index), 4), bank = record(2, bank_id, 12);
    if (!arc.p || !bank.p)
        return 0;
    Span seq = file(le16(arc.p),"SSAR"), instruments = file(le16(bank.p),"SBNK");
    if (seq.n != 52 || le32(seq.p+24) != 44 || le32(seq.p+28) != 1 ||
        le32(seq.p+32) || le16(seq.p+36) != bank_id || seq.p[38] > 127 ||
        le16(seq.p+44) != 0x81 || seq.p[47] != 127 || seq.p[48] || seq.p[49] != 255 ||
        instruments.n < 64 || !le32(instruments.p+56) || instruments.p[60] != 1)
        return 0;
    Span inst = part(instruments, le16(instruments.p+61), 10);
    if (!inst.p || inst.p[4] != seq.p[46] || le16(inst.p+2) >= 4 || inst.p[9] != 64)
        return 0;
    unsigned slot = le16(inst.p+2);
    Span wav = record(3, le16(bank.p+4+2*slot), 4);
    if (!wav.p)
        return 0;
    Span waves = file(le16(wav.p), "SWAR");
    unsigned i = le16(inst.p);
    if (waves.n < 60 || i >= le32(waves.p+56) || i >= (waves.n-60)/4)
        return 0;
    unsigned at = le32(waves.p+60+4*i);
    Span w = part(waves, at, 16);
    if (!w.p || w.p[0] != 2 || w.p[1] || le16(w.p+2) != PC_EFFECT_HZ ||
        le16(w.p+6) != 1 || w.p[14] > 88 || w.p[15])
        return 0;
    out->sample = (int16_t)le16(w.p+12);
    out->index = w.p[14];
    out->volume = seq.p[38];
    out->adpcm = part(waves, (size_t)at+16, (size_t)le32(w.p+8)*4);
    return out->adpcm.n != 0;
}

/* Low nibble first. Round the combined magnitude once before applying sign. */
static void decode(Span data, size_t cursor, int *sample, int *index) {
    static const int step[] = {
        7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,73,80,
        88,97,107,118,130,143,157,173,190,209,230,253,279,307,337,371,408,449,494,
        544,598,658,724,796,876,963,1060,1166,1282,1411,1552,1707,1878,2066,2272,
        2499,2749,3024,3327,3660,4026,4428,4871,5358,5894,6484,7132,7845,8630,9493,
        10442,11487,12635,13899,15289,16818,18500,20350,22385,24623,27086,29794,32767
    };
    static const int change[] = {-1,-1,-1,-1,2,4,6,8};
    unsigned nibble = (data.p[cursor/2] >> ((cursor&1)*4)) & 15;
    int d = (step[*index] * (2*(int)(nibble & 7) + 1)) >> 3;
    *sample += nibble & 8 ? -d : d;
    if (*sample < -32768) *sample = -32768;
    if (*sample > 32767) *sample = 32767;
    *index += change[nibble&7];
    if (*index < 0) *index = 0;
    if (*index > 88) *index = 88;

}

static void pitch(PcVoice *v, int target, unsigned frames) {
    Effect *e = (Effect *)v;
    v->pitch = (int16_t)target;
    SoundRamp *r = &e->pitch_ramp;
    /* Multiplication also defines negative pitch targets in C. */
    r->target = v->pitch * 256;
    r->frames = (short)frames;
    if (!frames) {
        r->current = r->target;
        e->pitch = v->pitch;
    } else {
        int delta = r->target-r->current;
        int step = delta/(int)frames;
        r->step = (short)(step ? step : delta < 0 ? -1 : 1);
    }
}
static void gain(PcVoice *v, int frames) {
    Effect *e = (Effect *)v;
    if (e->stop) return; /* NNS_SndPlayerMoveVolume cannot cancel a stop. */
    if (frames < 0 || frames > 65535) frames = 0;
    int level = v->gain > 127 ? 127 : v->gain;
    if (e->streaming) {
        if (!e->stream_gain.frames) Sound_SetFaderValue(&e->stream_gain,(int)e->gain);
        if (frames) Sound_StartRamp(&e->stream_gain,level,frames);
        else Sound_SetFaderValue(&e->stream_gain,level);
    } else {
        if (NNSi_SndFaderIsFinished(&e->fader)) e->fader.target = (int)e->gain * 256;
        NNSi_SndFaderSet(&e->fader,level * 256,frames);
    }
    if (!frames) e->gain = level;
}
static void fade(PcVoice *v, int frames) {
    Effect *e = (Effect *)v;
    if (v->flags & 0x4003) frames = 0;
    v->flags &= ~0x2001;
    if (frames <= 0 || frames > 65535) {
        release_voice(e);
        return;
    }
    if (e->stop) return;
    v->gain = 0;
    gain(v,frames);
    e->stop = 1;
    if (e->sequence) lower_channel_priority(e->sequence);
    v->flags |= 0x400;
}

/* EUR STRM files are non-looping PCM8 with one planar stereo block.
 * Keep borrowed channel pointers and a rational playback clock. */
typedef struct {
    Effect effect;
    const int8_t *left, *right;
    uint64_t phase;
    unsigned rate, length, produced;
    const int8_t *rows[8][2];
} Stream;
/* Four logical music handles and eight effect handles share a budget of
 * eight resident STRM readers. A running capture takes one reader. */
enum { MUSIC = 4, STREAM_EFFECTS = 8, HANDLES = MUSIC + STREAM_EFFECTS };
static Stream streams[HANDLES];

/* 0203bdec starts with three rows of lead. 0203b8fc fills an
 * eight-row ring to at most seven ahead. The resident PCM8 bank
 * allows each row to borrow its two planes without a sector copy. */
enum { ROW_SAMPLES = 512 };
static void stream_fill(Stream *s, unsigned rows) {
    unsigned consumed = (unsigned)(s->phase / PC_EFFECT_HZ) / ROW_SAMPLES;
    while (rows-- && s->produced < consumed + 7) {
        size_t start = (size_t)s->produced * ROW_SAMPLES;
        if (start >= s->length)
            break;
        unsigned slot = s->produced++ & 7;
        s->rows[slot][0] = s->left + start;
        s->rows[slot][1] = s->right + start;
    }
}

/* 02037ac4 / 0203c3dc / 0203b830. Archive loads complete inline
 * on the window thread, so there is no outstanding archive job.
 * An exhausted source (flag 2) no longer competes for reads.
 * Service the wake after sampling pressure, before the next poll. */
int Sound_GetStreamShortageLevel(void) {
    unsigned level = 0;
    for (int i = 0; i < HANDLES; ++i) {
        Stream *s = &streams[i];
        if (!s->length || s->effect.voice.state < 0) continue;
        unsigned consumed = (unsigned)(s->phase / PC_EFFECT_HZ) / ROW_SAMPLES;
        unsigned reserve = (size_t)s->produced * ROW_SAMPLES >= s->length ? 8 :
            s->produced > consumed ? s->produced-consumed : 0;
        unsigned r = !reserve ? 4 : reserve > 4 ? 1 : reserve > 2 ? 2 : 3;
        if (r > level) level = r;
    }
    return (int)level;
}

unsigned pc_stream_milliseconds(unsigned slot) {
    if (slot >= 20 && slot < 28) slot -= 16;
    else if (slot >= MUSIC) return 0;
    if (!streams[slot].length) return 0;
    Stream *s = &streams[slot];
    uint64_t ms = (s->phase / PC_EFFECT_HZ) * 1000 / s->rate;
    return ms ? (unsigned)ms : 1;
}

int Sound_WakeAndCheckLoadOrLowBuffer(int wake) {
    int busy = Sound_GetStreamShortageLevel() >= 3;
    if (wake) {
        for (int i = 0; i < HANDLES; ++i)
            if (streams[i].length && streams[i].effect.voice.state >= 0)
                stream_fill(&streams[i],1);
    }
    return busy;
}

static PcVoice *prepare_stream(Stream *stream, const PcSoundRecord *r, unsigned key, int slot, int flags) {
    if (slot < 0x8000 || slot > 0x8003)
        return NULL;
    Span entry = record(7, le16(r->index), 8);
    if (!entry.p || entry.p[4] > 127)
        return NULL;
    Span s = file(le16(entry.p), "STRM");
    if (s.n < 104 || le32(s.p+20) != 80 || s.p[24] || s.p[25] || s.p[26] != 2 ||
        !le16(s.p+28) || le32(s.p+32) || le32(s.p+40) != 104 || le32(s.p+44) != 1 ||
        memcmp(s.p+96, "DATA", 4) || le32(s.p+100) != s.n-96)
        return NULL;
    unsigned length = le32(s.p+36);
    if (!length || length > (s.n-104)/2 || le32(s.p+48) != length ||
        le32(s.p+52) != length || le32(s.p+56) != length || le32(s.p+60) != length)
        return NULL;
    *stream = (Stream){
        .effect = {.voice = {.state = slot & 3, .key = key, .priority = r->priority,
                             .flags = flags & 0x200, .gain = 127, .tempo=256, .pan={64<<8,64<<8,0,0}, .pause_gain=127, .alias = 65535},
                   .gain = 127, .volume = entry.p[4], .streaming = 1},
        .left = (const int8_t *)s.p + 104, .right = (const int8_t *)s.p + 104 + length,
        .rate = le16(s.p+28), .length = length
    };
    stream_fill(stream, 3);
    return &stream->effect.voice;
}

static int16_t clamp_sample(int sample) {
    return sample > 32767 ? 32767 : sample < -32768 ? -32768 : sample;
}


static unsigned master = 127;
static int mono_output;
void pc_audio_master(unsigned level, int mono) {
    master = level > 127 ? 127 : level;
    mono_output = mono;
}
/* Sound_SetPan applies independent offsets to track masks 1 and 2
 * for SOUND_DEF_SEPARATE_PAN. A simple SSAR uses track zero. */
static int track_pan(const Effect *e, unsigned track) {
    int pan = e->voice.pan.current >> 8;
    if (!e->separate_pan) return pan;
    if (!track && pan > 64) return 64 + 2*(pan-64);
    if (track == 1 && pan < 64) return 64 + 2*pan-127;
    return 64;
}
/* DS channel multipliers use units of 1/128, with 127 encoding unity. */
static int channel_gain(int sample, int gain) {
    return gain == 127 ? sample : (sample * gain) >> 7;
}
static void pan_sample(double value, double pan, int *left, int *right) {
    int p = (int)fmax(0,fmin(127,pan)), sample = (int)value;
    *left += channel_gain(sample,127-p);
    *right += channel_gain(sample,p);
}

/* Sound_UpdateStreams and NNS_SndStrmSetVolume, for the native
 * player's combined level and neutral channel offset. */
static unsigned stream_volume(unsigned archive_level, unsigned level) {
    unsigned v = (((archive_level * 0x40a0) >> 14) * ((level * 0x40a0) >> 14)) >> 7;
    /* The software gain already includes the fade. A full fade factor
     * is 128 in the stream player's fixed point arithmetic. */
    return SND_CalcChannelVolume(gSndVolumeTenthDb[v > 127 ? 127 : v]);
}
static int channel_sample(int sample, unsigned volume) {
    static const unsigned shift[] = {0,1,2,4};
    return channel_gain(sample,volume & 127) >> shift[volume >> 8];
}
static int stream_sample(int8_t sample, unsigned volume) {
    return channel_sample(sample*256,volume);
}

/* NNSi_SndPlayerMain adds the initial and fader levels in tenths
 * of a dB. The native player has neutral group and extra levels. */
static int player_db(unsigned initial, unsigned level) {
    int db = gSndVolumeTenthDb[initial] + gSndVolumeTenthDb[level];
    return db < -32768 ? -32768 : db;
}
static int sequence_sample(int sample, const Effect *e, unsigned track_level) {
    unsigned level = e->gain >= 127 ? 127 : (unsigned)e->gain;
    int db = player_db(e->volume,level) + gSndVolumeTenthDb[track_level];
    return channel_sample(sample,SND_CalcChannelVolume(db));
}
static double category(const PcVoice *v);
#include "audio_sequence.inc"

static void release_voice(Effect *e) {
    if (e->duck) {
        if (!--ducks) Sound_FadeGlobalVolume(0,127,8);
        e->duck = 0;
    }
    if (e->sequence) release_channels(e->sequence);
    e->voice.state = -1;
}

static double category(const PcVoice *v) {
    unsigned group = !(v->key & 0x1000000) ? 0 : (v->key & 0x2000000) ? 2 : 1;
    return (gSoundCategoryVolumes[group].ramp.current >> 8)/127.;
}

int Sound_FadeChannelVolume(int id, unsigned mask, int volume, unsigned short frames) {
    if (mask < 65536 && mask >= TRACKS) return 0;
    if (mask < TRACKS) mask = 1u << mask;
    if (volume < 0 || volume > 127 || frames > 32767) return 0;
    for (int i = 0; i < 4; ++i) {
        Effect *e = &streams[i].effect;
        if (!e->sequence || e->voice.state < 0 || (uint16_t)e->voice.key != (uint16_t)id) continue;
        for (int j = 0; j < TRACKS; ++j)
            if (mask & (1u << j)) Sound_StartShortRamp(&e->sequence->track[j].level,volume,frames);
        return 1;
    }
    return 0;
}

static void step_controls(Effect *e) {
    if (!occupied(e)) return;
    if (e->sequence)
        for (int j = 0; j < TRACKS; ++j)
            Sound_StepTrackFade(&e->sequence->track[j].level);
    PcVoice *v = &e->voice;
    if (e->streaming) {
        Sound_StepLinearRamp(&v->pan);
        if (Sound_StepLinearRamp(&e->stream_gain)) e->gain = e->stream_gain.current >> 8;
    } else if (!NNSi_SndFaderIsFinished(&e->fader)) {
        NNSi_SndFaderUpdate(&e->fader);
        e->gain = NNSi_SndFaderGet(&e->fader) >> 8;
    }
    if (e->stop && (e->streaming ? !e->stream_gain.frames : NNSi_SndFaderIsFinished(&e->fader))) {
        release_voice(e);
        return;
    }
    if (Sound_StepLinearRamp(&e->pitch_ramp)) e->pitch = e->pitch_ramp.current >> 8;
    if (v->pause_frames) {
        v->pause_gain += (v->pause_target-v->pause_gain)/v->pause_frames;
        if (!--v->pause_frames && !v->pause_target) {
            v->flags = (v->flags & ~0x2000) | 1;
            v->mode = 3;
        }
    }
}
/* Sound_UpdatePlayback steps each ramp once, even after several blanks.
 * Mixing a variable number of device buffers must not step these again. */
static void update_controls(void) {
    if (!archive.p) return;
    for (int i = 0; i < 3; ++i) Sound_StepLinearRamp(&gSoundCategoryVolumes[i].ramp);
    for (int i = 0; i < HANDLES; ++i) step_controls(&streams[i].effect);
    for (int i = 0; i < EFFECT_COUNT; ++i) step_controls(&pool[i]);
}
static int ready(Effect *e) {
    PcVoice *v = &e->voice;
    if (v->flags & 1) return 0;
    if (v->flags & 0x4000) {
        v->flags &= ~0x4000;
        if (NNSi_SndFaderIsFinished(&e->fader)) e->gain = v->gain > 127 ? 127 : v->gain;
        if (!e->pitch_ramp.frames) {
            e->pitch = v->pitch;
            e->pitch_ramp.current = e->pitch_ramp.target = v->pitch * 256;
        }
    }
    return 1;
}

static PcVoice *load(const PcSoundRecord *r, unsigned key, int slot, int value, int flags) {
    if ((r->kind & 15) == 4 && !value)
        return prepare_stream(&streams[slot & 3],r,key,slot,flags);
    Effect fresh = {0};
    if ((slot != -1 && !(key & 0x1000000)) || value || !resolve(r,&fresh))
        return NULL;
    return install_effect(fresh,r,key,slot,flags);
}
static int busy(const PcVoice *except) {
    for (int i = 0; i < EFFECT_COUNT + HANDLES; ++i) {
        const Effect *e = i < EFFECT_COUNT ? &pool[i] : &streams[i-EFFECT_COUNT].effect;
        if (occupied(e) && &e->voice != except && !(e->voice.flags & 0x3003))
            return 1;
    }
    return 0;
}
static PcVoice *defer(int slot, unsigned key, int value, int flags) {
    (void)slot; (void)key; (void)value; (void)flags;
    return NULL; /* Deferred music is not supported. */
}
PcSoundDriver pc_effect_driver(void) {
    return (PcSoundDriver){load,fade,defer,busy,gain};
}

static PcVoice *start_stream(const PcSoundRecord *r, unsigned key, int slot, int flags) {
    int index = slot & 3;
    int capacity = STREAM_EFFECTS - pc_capture_active();
    if (key & 0x1000000) {
        Effect *entries[STREAM_EFFECTS];
        for (int i = 0; i < STREAM_EFFECTS; ++i) entries[i] = &streams[MUSIC+i].effect;
        if (slot >= 0) slot &= 7;
        int n = effect_slot(entries,capacity,r,key,slot,flags);
        if (n < 0) return NULL;
        index = MUSIC+n;
    }
    unsigned age = 1;
    for (int i = 0; i < HANDLES; ++i) {
        Stream *s = &streams[i];
        if (i == index || !s->length || s->effect.voice.state < 0) continue;
        if (--capacity <= 0) return NULL;
        if (age <= s->effect.age) age = s->effect.age+1;
    }
    Stream *dest = streams+index;
    PcVoice *v = prepare_stream(dest,r,key,0x8000 | (index & 3),flags);
    if (!v) return NULL;
    dest->effect.age = age;
    dest->effect.requested_slot = slot;
    if (index >= MUSIC) v->state = index+16;
    else release_channels(sequencers+index);
    return v;
}

static PcVoice *full_load(const PcSoundRecord *r, unsigned key, int slot, int value, int flags) {
    int music = !(key & 0x1000000);
    if (music && (slot < 0x8000 || slot > 0x8003)) return NULL;
    Effect fresh = {0};
    Sequence seq = {0};
    PcVoice *v;
    if ((r->kind & 15) == 4) {
        v = start_stream(r,key,slot,flags);
        if (!v) return NULL;
    } else {
        int simple = !music && resolve(r,&fresh);
        if (!simple && !sequence_prepare(&seq,r,&fresh.volume)) return NULL;
        if (music) {
            unsigned i = slot & 3;
            fresh.voice = (PcVoice){.state=i,.key=key,.priority=r->priority,.flags=flags & 0x200,
                .gain=127,.alias=65535,.tempo=256,.pause_gain=127,.pan={64<<8,64<<8,0,0},.move_pitch=pitch};
            fresh.separate_pan = r->attr & 0x40;
            fresh.gain = 127;
            streams[i] = (Stream){.effect=fresh};
            v = &streams[i].effect.voice;
        } else {
            v = install_effect(fresh,r,key,slot,flags);
            if (!v) return NULL;
        }
        Sequence *dest = sequencers+v->state;
        release_channels(dest);
        if (!simple) {
            *dest = seq;
            dest->clock = PC_EFFECT_HZ * 60 * 256;
            ((Effect *)v)->sequence = dest;
        }
    }
    if (value > 0) {
        ((Effect *)v)->gain = 0;
        gain(v,value);
    }
    return v;
}
static PcVoice *resident_start(int slot, unsigned key, int value, int flags) {
    const PcSoundRecord *rec = pc_sound_record(key);
    return rec ? full_load(rec,key,slot | 0x8000,value,flags) : NULL;
}
PcSoundDriver pc_audio_driver(void) {
    return (PcSoundDriver){full_load,fade,resident_start,busy,gain};
}
static uint64_t silent_phase;
void pc_effect_detach(void) {
    pc_sound_bind_controls(NULL);
    silent_phase = 0;
    audio_errors = ducks = 0;
    pc_audio_master(127,0);
    memset(sequencers,0,sizeof sequencers);
    memset(channels,0,sizeof channels);
    archive = info = fat = (Span){0};
    memset(pool,0,sizeof pool);
    memset(streams, 0, sizeof streams);
    Sound_StopCaptureEffect();
    reverb = -1;
}
static size_t mix(int16_t *out, size_t count, int stereo) {
    int ended = 0;
    size_t played = 0;
    for (size_t n = 0; n < count; ++n) {
        int left = 0, right = 0;
        for (int i = 0; i < EFFECT_COUNT + 4; ++i) {
            Effect *e = i < EFFECT_COUNT ? &pool[i] : &streams[i-EFFECT_COUNT].effect;
            if (!active_effect(e) || !ready(e)) continue;
            if (e->sequence) {
                if (e->voice.state < 0 || !sequence_mix(e,&left,&right)) {
                    release_voice(e);
                    ended |= i >= EFFECT_COUNT;
                } else played = n+1;
                continue;
            }
            while (e->cursor <= (size_t)e->position && e->cursor/2 < e->adpcm.n)
                decode(e->adpcm,e->cursor++,&e->sample,&e->index);
            if ((size_t)e->position/2 >= e->adpcm.n) {
                release_voice(e);
                continue;
            }
            e->position += e->pitch ? exp2(fmax(-4,fmin(4,e->pitch/768))) : 1;
            pan_sample(e->sample*e->gain*e->volume/(127.0*127.0)*(e->voice.pause_gain/127.)*category(&e->voice),
                       track_pan(e,0),&left,&right);
            played = n+1;
        }
        for (int i = 0; i < HANDLES; ++i) {
            Stream *s = &streams[i];
            Effect *e = &s->effect;
            if (!s->length || e->voice.state < 0 || !ready(e)) continue;
            unsigned index = (unsigned)(s->phase / PC_EFFECT_HZ);
            double level = category(&e->voice) * (e->voice.pause_gain/127.) * e->gain;
            unsigned volume = stream_volume(e->volume,(unsigned)fmax(0,fmin(127,level)));
            unsigned row = index / ROW_SAMPLES, sample = index % ROW_SAMPLES;
            if (row >= s->produced)
                stream_fill(s, 4);
            /* Sound_UpdateStreams moves one plane across the stereo
             * field and leaves the other at its original endpoint. */
            int pan = e->voice.pan.current >> 8;
            pan_sample(stream_sample(s->rows[row & 7][0][sample],volume),
                       pan >= 64 ? 2*(pan-64) : 0,&left,&right);
            pan_sample(stream_sample(s->rows[row & 7][1][sample],volume),
                       pan >= 64 ? 127 : 2*pan,&left,&right);
            s->phase += s->rate;
            if (s->phase >= (uint64_t)s->length * PC_EFFECT_HZ || e->voice.state < 0) {
                release_voice(e);
                ended |= i < MUSIC;
            }
            played = n + 1;
        }
        if (mono_output) left = right = (left+right)/2;
        left = (int)((int64_t)left*master/127);
        right = (int)((int64_t)right*master/127);
        if (stereo) {
            out[2*n] = clamp_sample(left);
            out[2*n+1] = clamp_sample(right);
        } else {
            out[n] = clamp_sample((left + right) / 2);
        }
    }
    if (ended)
        pc_sound_select();
    return played;
}

size_t pc_effect_mix(int16_t *mono, size_t count) {
    return mix(mono, count, 0);
}

/* Interpolate only the delayed contribution. The dry path has neither
 * resampling nor extra latency. Round signed samples symmetrically. */
static int delayed(int a, int b, unsigned fraction) {
    if (!fraction) return a;
    int64_t value = (int64_t)a*(CAPTURE_NUM-fraction) + (int64_t)b*fraction;
    return (int)((value + (value < 0 ? -CAPTURE_NUM/2 : CAPTURE_NUM/2))/CAPTURE_NUM);
}

/* Both clocks use a common unit. At the original capture rate scale
 * equals CAPTURE_NUM, so the two taps collapse to the exact EUR kernel. */
static void filter_at_scale(int16_t *out, size_t count, unsigned scale) {
    if (!capturing) return;
    uint64_t block = (uint64_t)CAPTURE_FRAMES * scale;
    unsigned span = (capture_mode == 1 ? 2 : 24) * scale;
    unsigned lag = span / CAPTURE_NUM, fraction = span % CAPTURE_NUM;
    for (size_t i = 0; i < count; ++i, out += 2) {
        int x = out[0], y = out[1];
        unsigned a = (capture_pos + 24 - lag) % 24;
        unsigned b = (a + 23) % 24;
        /* Saturation applies to feedback crossing a capture boundary,
         * never to a partial write to the output device. */
        int tail = capture_phase + span >= block;
        if (capture_mode == 1) {
            int delay = delayed(history[a][0],history[b][0],fraction);
            history[capture_pos][0] = tail ? clamp_sample(x-y) : x-y;
            x += delay;
            y -= delay;
        } else if (capture_mode == 2) {
            x += delayed(history[a][0],history[b][0],fraction);
            y += delayed(history[a][1],history[b][1],fraction);
            history[capture_pos][0] = ((tail ? clamp_sample(y) : y) + 1) >> 2;
            history[capture_pos][1] = ((tail ? clamp_sample(x) : x) + 1) >> 2;
        } else if (capture_mode == 3) {
            x = y = (x+y+1) >> 1;
        }
        out[0] = clamp_sample(x);
        out[1] = clamp_sample(y);
        if (++capture_pos == 24) capture_pos = 0;
        capture_phase += CAPTURE_NUM;
        if (capture_phase >= block) capture_phase -= block;
    }
}

static void filter_stereo(int16_t *out, size_t count) {
    filter_at_scale(out,count,HOST_SCALE);
}

size_t pc_audio_stereo(int16_t *output, size_t frames) {
    size_t played = mix(output, frames, 1);
    filter_stereo(output, frames);
    return played;
}

/* Advance a muted device by the DS display period, without rounding
 * away the fractional sample on each frame. */
void pc_audio_silent_tick(void) {
    int16_t scratch[2 * 370];
    silent_phase += (uint64_t)PC_EFFECT_HZ * 560190;
    pc_audio_stereo(scratch, silent_phase / 33513982);
    silent_phase %= 33513982;
}

PcAudioInventory pc_audio_inventory(void) {
    PcAudioInventory result = {0};
    for (unsigned id = 0; id < 65536; ++id) {
        const PcSoundRecord *r = pc_sound_record(id);
        if (!r) break;
        Effect e = {0};
        Sequence seq = {0};
        if ((r->kind & 15) == 4) {
            Stream temp;
            if (prepare_stream(&temp,r,id,0x8000,0)) ++result.streams;
            else ++result.unavailable;
        } else if (resolve(r,&e)) ++result.simple;
        else if (!sequence_prepare(&seq,r,&e.volume)) ++result.unavailable;
        else if ((r->kind & 15) == 1) ++result.sequences;
        else ++result.compound;
    }
    return result;
}
