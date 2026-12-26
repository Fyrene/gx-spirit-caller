#include "effect_audio.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

typedef struct { const uint8_t *p; size_t n; } Span;
static Span archive, info, fat;
static unsigned le16(const uint8_t *p) { return p[0] | p[1] << 8; }
static unsigned le32(const uint8_t *p) { return le16(p) | (le16(p+2) << 16); }
static Span part(Span s, size_t at, size_t n) {
    return at <= s.n && n <= s.n-at ? (Span){s.p+at,n} : (Span){0};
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
    if (s.n < 24 || memcmp(s.p,tag,4) || le32(s.p+8) != s.n || memcmp(s.p+16,"DATA",4))
        return (Span){0};
    return s;
}

typedef struct {
    PcVoice voice;
    Span adpcm;
    size_t cursor;
    int sample, index;
    unsigned volume;
    double position, gain, pitch;
    int gain_ticks, pitch_ticks, stop;
} Effect;
static Effect pool[24];

/* Accept only a single instrument at its root pitch, full velocity,
 * zero gate, end. More complex sequences need a separate sequencer. */
static int resolve(const PcSoundRecord *r, Effect *out) {
    if ((r->kind & 15) != 3)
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

/* Nitro IMA uses low nibbles first and saturates symmetrically. */
static void advance(Effect *e) {
    static const int step[] = {
        7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,73,80,
        88,97,107,118,130,143,157,173,190,209,230,253,279,307,337,371,408,449,494,
        544,598,658,724,796,876,963,1060,1166,1282,1411,1552,1707,1878,2066,2272,
        2499,2749,3024,3327,3660,4026,4428,4871,5358,5894,6484,7132,7845,8630,9493,
        10442,11487,12635,13899,15289,16818,18500,20350,22385,24623,27086,29794,32767
    };
    static const int change[] = {-1,-1,-1,-1,2,4,6,8};
    unsigned nibble = (e->adpcm.p[e->cursor/2] >> ((e->cursor&1)*4)) & 15;
    int s = step[e->index], d = s >> 3;
    if (nibble & 1) d += s >> 2;
    if (nibble & 2) d += s >> 1;
    if (nibble & 4) d += s;
    e->sample += nibble & 8 ? -d : d;
    if (e->sample < -32767) e->sample = -32767;
    if (e->sample > 32767) e->sample = 32767;
    e->index += change[nibble&7];
    if (e->index < 0) e->index = 0;
    if (e->index > 88) e->index = 88;
    e->cursor++;
}

static void pitch(PcVoice *v, int target, unsigned frames) {
    Effect *e = (Effect *)v;
    v->pitch = (int16_t)target;
    e->pitch_ticks = (int)(frames*PC_EFFECT_HZ/60u);
    if (!e->pitch_ticks) e->pitch = v->pitch;
}
static void gain(PcVoice *v, int frames) {
    Effect *e = (Effect *)v;
    e->gain_ticks = frames > 0 && frames <= 65535 ? frames*PC_EFFECT_HZ/60 : 0;
    if (!e->gain_ticks) e->gain = v->gain;
}
static void fade(PcVoice *v, int frames) {
    Effect *e = (Effect *)v;
    e->stop = 1;
    v->gain = 0;
    gain(v, frames);
    if (!e->gain_ticks) v->state = -1;
}
static PcVoice *load(const PcSoundRecord *r, unsigned key, int slot, int value, int flags) {
    Effect fresh = {0};
    if (slot != -1 || value || !resolve(r,&fresh))
        return NULL;
    for (int i = 0; i < 24; ++i) {
        if (pool[i].adpcm.p && pool[i].voice.state >= 0)
            continue;
        fresh.voice = (PcVoice){.state=i+4,.key=key,.priority=r->priority,.flags=flags,
                                .gain=127,.move_pitch=pitch,.alias=65535};
        fresh.gain = 127;
        pool[i] = fresh;
        return &pool[i].voice;
    }
    return NULL;
}
static int busy(const PcVoice *except) {
    for (int i = 0; i < 24; ++i)
        if (pool[i].adpcm.p && pool[i].voice.state >= 0 && &pool[i].voice != except)
            return 1;
    return 0;
}
static PcVoice *defer(int slot, unsigned key, int value, int flags) {
    (void)slot; (void)key; (void)value; (void)flags;
    return NULL; /* Deferred music is not supported. */
}
PcSoundDriver pc_effect_driver(void) {
    return (PcSoundDriver){load,fade,defer,busy,gain};
}
void pc_effect_detach(void) {
    archive = info = fat = (Span){0};
    memset(pool,0,sizeof pool);
}
size_t pc_effect_mix(int16_t *mono, size_t count) {
    size_t played = 0;
    for (size_t n = 0; n < count; ++n) {
        int total = 0;
        for (int i = 0; i < 24; ++i) {
            Effect *e = &pool[i];
            if (!e->adpcm.p || e->voice.state < 0)
                continue;
            while (e->cursor <= (size_t)e->position && e->cursor/2 < e->adpcm.n)
                advance(e);
            if ((size_t)e->position/2 >= e->adpcm.n) {
                e->voice.state = -1;
                continue;
            }
            if (e->gain_ticks) {
                e->gain += (e->voice.gain-e->gain)/e->gain_ticks;
                if (!--e->gain_ticks && e->stop) e->voice.state = -1;
            }
            if (e->pitch_ticks) {
                e->pitch += (e->voice.pitch-e->pitch)/e->pitch_ticks;
                --e->pitch_ticks;
            }
            e->position += e->pitch ? exp2(fmax(-4,fmin(4,e->pitch/768))) : 1;
            total += (int)(e->sample*e->gain*e->volume/(127.0*127.0));
            played = n+1;
        }
        mono[n] = (int16_t)(total>32767 ? 32767 : total < -32768 ? -32768 : total);
    }
    return played;
}
