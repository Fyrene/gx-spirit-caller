#undef NDEBUG
#include <assert.h>
#include "effect_audio.c"
static PcSoundRecord records[64];
/* ORIGINAL */
static void *func_02088d7c(void) { return NULL; }
static unsigned seed = 41;
static unsigned draw(void) {
    seed = seed * 1664525u + 1013904223u;
    return seed >> 8;
}
static void release_slot(int i) {
    Entry *p = &gSoundEntries[i];
    if (p->active < 0) return;
    func_02036c6c(p,1);
    p->active = -1;
    p->flags = 0;
    p->id = 0;
    pool[i-4].voice.state = -1;
}
int main(void) {
    static const unsigned char silence[128];
    unsigned denied = 0, pending = 0, reused = 0, free_slots = 0;
    for (int i = 0; i < 28; i++)
        gSoundEntries[i].active = gSoundEntries[i].priority = gSoundEntries[i].age = -1;
    for (unsigned i = 0; i < 64; i++) {
        records[i].priority = (i < 32 ? 64 : draw() & 255);
        records[i].limit = i % 3;
    }
    for (int n = 0; n < 100000; ++n) {
        if (draw()%5 == 0) release_slot(4+draw()%16);
        if (draw()%9 == 0) {
            int16_t sample;
            pc_effect_mix(&sample,1);
            for (int i = 4; i < 20; ++i) gSoundEntries[i].flags &= ~0x4000;
        }
        unsigned id = draw() % (n < 50000 ? 32 : 64), key = 0x9300000 | id;
        PcSoundRecord *r = records+id;
        int flags = 0x1400 | (draw()%5);
        int limit = (flags & 31) <= 1 ? r->limit+1 : flags & 31;
        int pick = func_0203694c(key,id,-1,limit,0x1000);
        assert(pick >= 4 && pick < 20);
        Entry *p = &gSoundEntries[pick];
        int ok = func_020366b0(key,pick);
        if (!ok) ++denied;
        else if (func_020353cc((Obj_020353cc *)p,key)) { ok = 0; ++pending; }
        Effect e = {.adpcm={silence,sizeof silence}};
        PcVoice *v = install_effect(e,r,key,flags);
        assert((v != NULL) == ok);
        if (ok) {
            assert(v->state == pick && v->key == key);
            if (p->active >= 0) ++reused;
            else ++free_slots;
            if (p->active >= 0 && p->id != key) {
                func_02036c6c(p,1);
                p->active = -1;
            }
            p->active = pick;
            p->flags = 0x4000;
            p->id = key;
            p->arg = id;
            p->slot = -1;
            func_02036c6c(p,0);
        }
        for (int i = 4; i < 20; ++i) {
            Entry *q = &gSoundEntries[i];
            Effect *a = &pool[i-4];
            assert(active_effect(a) == (q->active >= 0));
            if (q->active >= 0) {
                assert(a->voice.key == q->id && a->voice.flags == q->flags);
                if (ok) assert((int)a->age == q->age);
            }
        }
    }
    for (int i = 4; i < 20; ++i) release_slot(i);
    assert(!busy(NULL));
    Effect one = {.adpcm={silence,sizeof silence}};
    PcVoice *v = install_effect(one,records,0x9300000,0x1401);
    assert(v && busy(NULL) && !busy(v) && v->flags == 0x4000);
    v->gain = 76;
    v->pitch = 128;
    int16_t samples[256];
    assert(pc_effect_mix(samples,1) == 1);
    assert(!v->flags && pool[15].gain == 76 && pool[15].pitch == 128);
    fade(v,1);
    assert(v->flags == 0x400);
    pc_effect_mix(samples,256);
    assert(v->state < 0 && !busy(NULL));
    assert(denied && pending && reused && free_slots);
    printf("automatic effects %u free %u reused %u priority refusals %u pending refusals\n",
           free_slots,reused,denied,pending);
}
