/* Resident SDAT reader. All offsets are relative to the owning span.
 * No disk addresses, track cursors or channels escape the mixer thread. */

enum { TRACKS = 16, CHANNELS = 24, STACK = 8 };
typedef struct {
    size_t pc, returns[STACK], loops[STACK];
    unsigned wait, instrument, depth, nesting, repeat[STACK];
    int active, note_wait, transpose, bend, range, pan, volume, expression;
    int attack, decay, sustain, release, priority, tie, tune, condition;
    unsigned mod_depth, mod_rate, mod_type, mod_range, mod_delay;
    int porta, porta_key, porta_time;
    SoundShortRamp level;
} Track;
typedef struct Sequence {
    Span code, bank, waves[4];
    Track track[TRACKS];
    uint64_t clock;
    unsigned bpm, master, channel_priority;
    int16_t vars[32];
} Sequence;
typedef struct {
    Sequence *owner;
    Track *track;
    Span data;
    unsigned type, rate, length, loop, cursor, gate, priority;
    int sample, index, saved_sample, saved_index, velocity, pan, note;
    double phase, envelope, attack, decay, sustain, release;
    unsigned age;
    double glide, glide_step, angle;
    int stage;
} Channel;
static Sequence sequencers[4 + EFFECT_COUNT];
static Channel channels[CHANNELS];
static unsigned audio_errors;
unsigned pc_audio_errors(void) { return audio_errors; }

static void release_channels(Sequence *seq) {
    for (unsigned i = 0; i < CHANNELS; ++i)
        if (channels[i].owner == seq) channels[i].owner = NULL;
}

/* Sound_StopEntry lowers channel priority, independently of the
 * definition priority used to select a game effect slot. */
static void lower_channel_priority(Sequence *seq) {
    seq->channel_priority = 0;
}

/* Compare player priorities for equal track priorities. The ARM7
 * weighting of conflicting track and player priorities is unknown. */
static int compare_priority(const Channel *a, const Channel *b) {
    if (a->priority != b->priority) return (int)a->priority - (int)b->priority;
    return (int)a->owner->channel_priority - (int)b->owner->channel_priority;
}

static void open_track(Track *t, size_t pc) {
    /* Track fades belong to the handle and can precede OPEN_TRACK. */
    *t = (Track){.level=t->level,.active=1,.pc=pc,.note_wait=1,.range=2,.volume=127,.expression=127,
                 .attack=-1,.decay=-1,.sustain=-1,.release=-1,.priority=64,.mod_rate=16,.mod_range=1};
}

static int sequence_prepare(Sequence *seq, const PcSoundRecord *rec, unsigned *volume) {
    unsigned kind = rec->kind & 15, offset = 0, bank;
    Span filedata;
    if (kind == 1) {
        Span entry = record(0,le16(rec->index),12);
        if (!entry.p) return 0;
        filedata = file(le16(entry.p),"SSEQ");
        bank = le16(entry.p+4);
        *volume = entry.p[6];
        seq->channel_priority = entry.p[7];
    } else if (kind == 2 || kind == 3) {
        Span entry = record(1,le16(rec->index),4);
        if (!entry.p) return 0;
        filedata = file(le16(entry.p),"SSAR");
        if (filedata.n < 44 || !le32(filedata.p+28)) return 0;
        if (rec->partner >= le32(filedata.p+28)) return 0;
        Span sub = part(filedata,32+12u*rec->partner,12);
        if (!sub.p) return 0;
        offset = le32(sub.p);
        bank = le16(sub.p+4);
        *volume = sub.p[6];
        seq->channel_priority = sub.p[7];
    } else return 0;
    if (*volume > 127 || filedata.n < 28) return 0;
    size_t start = le32(filedata.p+24);
    if (start < (kind == 1 ? 28 : 44 + 12u*rec->partner) || start >= filedata.n || offset >= filedata.n-start) return 0;
    seq->code = part(filedata,start,filedata.n-start);
    Span b = record(2,bank,12);
    if (!b.p) return 0;
    seq->bank = file(le16(b.p),"SBNK");
    if (seq->bank.n < 60 || le32(seq->bank.p+56) > (seq->bank.n-60)/4) return 0;
    for (int i = 0; i < 4; ++i) {
        Span arc = record(3,le16(b.p+4+2*i),4);
        if (arc.p) seq->waves[i] = file(le16(arc.p),"SWAR");
    }
    for (int i=0; i<TRACKS; ++i) Sound_StartShortRamp(&seq->track[i].level,127,0);
    open_track(seq->track,offset);
    seq->bpm = 120;
    seq->master = 127;
    for (int i = 0; i < 32; ++i) seq->vars[i] = -1;
    return 1;
}

/* A bank entry is a single sample, a key range or a table of splits. */
static Span instrument(Span b, unsigned index, unsigned key) {
    if (index >= le32(b.p+56)) return (Span){0};
    const uint8_t *row = b.p + 60 + index*4;
    size_t at = le16(row+1);
    if (row[0] == 1) return part(b,at,10);
    if (row[0] == 16) {
        Span range = part(b,at,2);
        if (!range.p || key < range.p[0] || key > range.p[1]) return (Span){0};
        at += 2 + 12*(key-range.p[0]);
    } else if (row[0] == 17) {
        Span split = part(b,at,8);
        if (!split.p) return (Span){0};
        unsigned i = 0;
        while (i < 8 && split.p[i] < key) ++i;
        if (i == 8) return (Span){0};
        at += 8 + 12*i;
    } else return (Span){0};
    Span region = part(b,at,12);
    return region.p && le16(region.p) == 1 ? part(region,2,10) : (Span){0};
}

static int start_note(Sequence *seq, Track *t, int key, unsigned velocity, unsigned gate) {
    Span inst = instrument(seq->bank,t->instrument,key);
    if (!inst.p || le16(inst.p+2) >= 4 || velocity > 127) return 0;
    Span a = seq->waves[le16(inst.p+2)];
    unsigned i = le16(inst.p);
    if (a.n < 60 || i >= le32(a.p+56) || i >= (a.n-60)/4) return 0;
    size_t at = le32(a.p+60+4*i);
    Span header = part(a,at,12);
    if (!header.p) return 0;
    const uint8_t *h = header.p;
    size_t prefix = 4u*le16(h+6), bytes = prefix + 4ull*le32(h+8);
    Span data = part(a,at+12,bytes);
    if (!data.p || !le16(h+2) || bytes > 0x7fffffffu || bytes <= prefix ||
        h[0] > 2 || (h[0] == 2 && (bytes <= 4 || data.p[2] > 88))) return 0;
    Channel c = {.owner=seq,.track=t,.type=h[0],.rate=le16(h+2),.gate=gate,
                 .priority=(unsigned)t->priority,.velocity=(int)velocity,
                 .pan=inst.p[9]-64,.note=key+t->transpose-inst.p[4]};
    if (t->porta) {
        c.glide = t->porta_key-key;
        c.glide_step = c.glide/fmax(1,t->porta_time ? t->porta_time*t->porta_time*2. :
            (double)gate*PC_EFFECT_HZ*60/(48*seq->bpm));
    }
    t->porta_key = key;
    if (c.type == 2) {
        c.sample = c.saved_sample = (int16_t)le16(data.p);
        c.index = c.saved_index = data.p[2];
        data = part(data,4,bytes-4);
        prefix = prefix >= 4 ? prefix-4 : 0;
    }
    c.data = data;
    c.length = c.type == 2 ? data.n*2 : data.n/(1+c.type);
    c.loop = h[1] ? (c.type == 2 ? prefix*2 : prefix/(1+c.type)) : c.length;
    if (!c.length || c.loop > c.length) return 0;
    /* Software envelopes use sample time, independent of output block size. */
    int attack = t->attack < 0 ? inst.p[5] : t->attack;
    int decay = t->decay < 0 ? inst.p[6] : t->decay;
    int sustain = t->sustain < 0 ? inst.p[7] : t->sustain;
    int release = t->release < 0 ? inst.p[8] : t->release;
    c.attack = 1.0/(1+abs(127-attack)*16);
    c.decay = 1.0/(1+abs(127-decay)*64);
    c.sustain = fmin(1,sustain/127.);
    c.release = 1.0/(1+abs(127-release)*48);
    Channel *victim = NULL;
    for (unsigned j = 0; j < CHANNELS; ++j) {
        Channel *v = channels+j;
        if (t->tie && v->owner == seq && v->track == t) {
            v->note = c.note;
            v->gate = gate;
            return 1;
        }
        if (!victim || !v->owner) victim = v;
        else if (victim->owner) {
            int order = compare_priority(v,victim);
            if (order < 0 || (!order && v->envelope < victim->envelope)) victim = v;
        }
    }
    if (!victim->owner || compare_priority(&c,victim) >= 0) *victim = c;
    return 1;
}

static int take(Span data, Track *t, unsigned bytes, unsigned *value) {
    Span field = part(data,t->pc,bytes);
    if (!field.p) return 0;
    *value = 0;
    for (unsigned i = 0; i < bytes; ++i) *value |= (unsigned)field.p[i] << (8*i);
    t->pc += bytes;
    return 1;
}
static int variable(Span data, Track *t, unsigned *value) {
    unsigned byte;
    *value = 0;
    for (int i = 0; i < 4; ++i) {
        if (!take(data,t,1,&byte)) return 0;
        *value = (*value << 7) | (byte & 127);
        if (!(byte & 128)) return 1;
    }
    return 0;
}
/* Run until a wait, a note with a gate, or end. Bound zero-time work
 * independently on each track so the device cannot be starved. */
static int dispatch(Sequence *seq, Track *t) {
    Span code = seq->code;
    if (t->wait && --t->wait) return 1;
    for (unsigned budget = 1024; budget; --budget) {
        unsigned op, v = 0, arg = 0;
        if (!take(code,t,1,&op)) return 0;
        int skip = 0;
        if (op == 0xa2) {
            skip = !t->condition;
            if (!take(code,t,1,&op)) return 0;
        }
        unsigned prefix = op;
        if ((op == 0xa0 || op == 0xa1) && !take(code,t,1,&op)) return 0;
        if (op < 128 || op == 0x93 || (op >= 0xb0 && op <= 0xbd))
            if (!take(code,t,1,&arg)) return 0;
        if (prefix == 0xa0) {
            unsigned lo,hi;
            if (!take(code,t,2,&lo) || !take(code,t,2,&hi)) return 0;
            int first = (int16_t)lo, last = (int16_t)hi;
            if (first > last) return 0;
            if (!skip) v = (uint16_t)(first + (int)Sound_GetRandomBelow(last-first+1));
        } else if (prefix == 0xa1) {
            if (!take(code,t,1,&v) || v >= 32) return 0;
            v = (uint16_t)seq->vars[v];
        } else if (op <= 0x81) {
            if (!variable(code,t,&v)) return 0;
        } else if (op == 0x93 || op == 0x94 || op == 0x95) {
            if (!take(code,t,3,&v) || v >= code.n) return 0;
        } else if (op >= 0xc0 && op <= 0xd6) {
            if (!take(code,t,1,&v)) return 0;
        } else if ((op >= 0xb0 && op <= 0xbd) || (op >= 0xe0 && op <= 0xe3) || op == 0xfe) {
            if (!take(code,t,2,&v)) return 0;
        } else if (op < 0xfc) return 0;
        if (skip) continue;
        if (op < 128) {
            if (!start_note(seq,t,op,arg,v)) return 0;
            if (t->note_wait) t->wait = v;
        } else if (op >= 0xb0 && op <= 0xbd) {
            if (arg >= 32) return 0;
            int x = seq->vars[arg], y = (int16_t)v;
            switch (op) {
            case 0xb0: x = y; break;
            case 0xb1: x += y; break;
            case 0xb2: x -= y; break;
            case 0xb3: x *= y; break;
            case 0xb4: if (y) x /= y; break;
            case 0xb5: x = y < 0 ? x >> (-y & 15) : (int)((unsigned)x << (y & 15)); break;
            case 0xb6: x = (int)Sound_GetRandomBelow(abs(y)+1)*(y < 0 ? -1 : 1); break;
            case 0xb8: t->condition = x == y; break;
            case 0xb9: t->condition = x >= y; break;
            case 0xba: t->condition = x > y; break;
            case 0xbb: t->condition = x <= y; break;
            case 0xbc: t->condition = x < y; break;
            case 0xbd: t->condition = x != y; break;
            default: return 0;
            }
            seq->vars[arg] = (int16_t)x;
        } else switch (op) {
        case 0x80: t->wait = v; break;
        case 0x81: t->instrument = v; break;
        case 0x93:
            if (arg >= TRACKS) return 0;
            open_track(seq->track+arg,v);
            break;
        case 0x94: t->pc = v; break;
        case 0x95:
            if (t->depth == STACK) return 0;
            t->returns[t->depth++] = t->pc;
            t->pc = v;
            break;
        case 0xc0: t->pan = (int)(v & 127)-64; break;
        case 0xc1: t->volume = v & 127; break;
        case 0xc2: seq->master = v & 127; break;
        case 0xc3: t->transpose = (int8_t)v; break;
        case 0xc4: t->bend = (int8_t)v; break;
        case 0xc5: t->range = v & 127; break;
        case 0xc6: t->priority = v & 127; break;
        case 0xc7: t->note_wait = v; break;
        case 0xc8: t->tie = v; break;
        case 0xc9: t->porta_key = v & 127; t->porta = 1; break;
        case 0xca: t->mod_depth = v & 127; break;
        case 0xcb: t->mod_rate = v & 127; break;
        case 0xcc: t->mod_type = v; break;
        case 0xcd: t->mod_range = v & 127; break;
        case 0xce: t->porta = v; break;
        case 0xcf: t->porta_time = v & 127; break;
        case 0xd0: t->attack = v & 127; break;
        case 0xd1: t->decay = v & 127; break;
        case 0xd2: t->sustain = v & 127; break;
        case 0xd3: t->release = v & 127; break;
        case 0xd4:
            if (t->nesting == STACK) return 0;
            t->loops[t->nesting] = t->pc;
            t->repeat[t->nesting++] = v;
            break;
        case 0xd5: t->expression = v & 127; break;
        case 0xd6: break; /* SDK debug print */
        case 0xe0: t->mod_delay = v; break;
        case 0xe1: if (!v || v > 4096) return 0; seq->bpm = v; break;
        case 0xe3: t->tune = (int16_t)v; break;
        case 0xfc:
            if (!t->nesting) return 0;
            arg = t->nesting-1;
            if (!t->repeat[arg] || --t->repeat[arg]) t->pc = t->loops[arg];
            else --t->nesting;
            break;
        case 0xfd: if (!t->depth) return 0; t->pc = t->returns[--t->depth]; break;
        case 0xfe: break; /* all track storage reserved at player creation */
        case 0xff: t->active = 0; return 1;
        default: return 0;
        }
        if (t->wait) return 1;
    }
    return 0;
}

static int sequence_tick(Sequence *seq) {
    for (unsigned i = 0; i < CHANNELS; ++i) {
        Channel *c = channels+i;
        if (c->owner == seq && c->gate && !--c->gate && !c->track->tie) c->stage = 3;
    }
    for (int i = 0; i < TRACKS; ++i) {
        Track *t = seq->track+i;
        if (!t->active) continue;
        if (!dispatch(seq,t)) return 0;
    }
    return 1;
}

static void sample_channel(Channel *c, Effect *e, int *left, int *right) {
    Track *t = c->track;
    if (!t->active && c->loop < c->length && !c->gate) c->stage = 3;
    if (c->phase >= c->length) {
        if (c->loop == c->length) { c->owner = NULL; return; }
        /* Capture the ADPCM predictor even if a large pitch step crosses
         * both the loop point and the end on a single sample. */
        if (c->type == 2 && c->cursor <= c->loop) {
            while (c->cursor < c->loop) decode(c->data,c->cursor++,&c->sample,&c->index);
            c->saved_sample = c->sample;
            c->saved_index = c->index;
        }
        c->phase = c->loop + fmod(c->phase-c->length,c->length-c->loop);
        c->cursor = c->loop;
        c->sample = c->saved_sample;
        c->index = c->saved_index;
    }
    unsigned at = (unsigned)c->phase;
    if (c->type == 2) {
        while (c->cursor <= at) {
            if (c->cursor == c->loop) {
                c->saved_sample = c->sample;
                c->saved_index = c->index;
            }
            decode(c->data,c->cursor++,&c->sample,&c->index);
        }
    } else if (c->type == 1) c->sample = (int16_t)le16(c->data.p+2*at);
    else c->sample = (int8_t)c->data.p[at]*256;
    switch (c->stage) {
    case 0: c->envelope += c->attack;
        if (c->envelope >= 1) { c->envelope = 1; c->stage = 1; }
        break;
    case 1: c->envelope -= c->decay;
        if (c->envelope <= c->sustain) { c->envelope = c->sustain; c->stage = 2; }
        break;
    case 3: c->envelope -= c->release;
        if (c->envelope <= 0) { c->owner = NULL; return; }
        break;
    }
    double mod = 0;
    if (t->mod_depth && c->age >= t->mod_delay*PC_EFFECT_HZ/192) {
        mod = sin(c->angle)*t->mod_depth*t->mod_range/128.;
        c->angle += 6.283185307179586 * t->mod_rate * 192 / (512.*PC_EFFECT_HZ);
        if (c->angle >= 6.283185307179586) c->angle -= 6.283185307179586;
    }
    ++c->age;
    double semitones = c->note + c->glide + (!t->mod_type ? mod : 0) + t->bend*t->range/128. + (e->pitch+t->tune)/64.;
    c->glide = fabs(c->glide) <= fabs(c->glide_step) ? 0 : c->glide-c->glide_step;
    c->phase += c->rate*exp2(fmax(-8,fmin(8,semitones/12)))/PC_EFFECT_HZ;
    double gain = c->velocity/127. * t->volume/127. * t->expression/127. *
        c->owner->master/127. * e->voice.pause_gain/127. * c->envelope * category(&e->voice);
    if (t->mod_type == 1) gain *= fmax(0,fmin(1,1+mod/64));
    int pan = track_pan(e,(unsigned)(t-c->owner->track)) + t->pan + c->pan;
    int sample = sequence_sample((int)(c->sample*gain),e,t->level.current >> 8);
    pan_sample(sample,pan + (t->mod_type == 2 ? mod : 0),left,right);
}

static int sequence_mix(Effect *e, int *left, int *right) {
    Sequence *seq = e->sequence;
    const unsigned period = PC_EFFECT_HZ * 60 * 256;
    while (seq->clock >= period) {
        seq->clock -= period;
        if (!sequence_tick(seq)) {
            ++audio_errors;
            if (audio_errors == 1) fprintf(stderr,"Audio: unsupported command or instrument in resource %u\n",e->voice.key & 65535);
            release_channels(seq);
            return 0;
        }
    }
    seq->clock += (uint64_t)seq->bpm * 48 * e->voice.tempo;
    int live = 0;
    for (unsigned i = 0; i < CHANNELS; ++i) {
        Channel *c = channels+i;
        if (c->owner == seq) {
            sample_channel(c,e,left,right);
            live |= c->owner != NULL;
        }
    }
    for (int i = 0; i < TRACKS; ++i) live |= seq->track[i].active;
    return live;
}
