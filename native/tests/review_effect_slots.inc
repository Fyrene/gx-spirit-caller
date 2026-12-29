#undef NDEBUG
#include <assert.h>
#include "effect_audio.c"
static PcSoundRecord records[64];
/* ORIGINAL */
static void *Snd_IsCaptureActive(void) { return NULL; }
static unsigned seed = 41;
static unsigned draw(void) {
    seed = seed * 1664525u + 1013904223u;
    return seed >> 8;
}
static void release_slot(int i) {
    Entry *p = &gSoundEntries[i];
    if (p->active < 0) return;
    Sound_UpdateEntryOrder(p,1);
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
    unsigned pinned=0, shared=0, guarded=0;
    for (int n = 0; n < 200000; ++n) {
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
        int slot = n < 100000 ? -1 : (int)(draw()%17)-1;
        int pick = Sound_ChooseEntryIndex(key,id,slot,limit,0x1000);
        Effect e = {.adpcm={silence,sizeof silence}};
        if (pick == -2) {
            assert(slot >= 0 && limit > 1);
            Effect before[EFFECT_COUNT];
            memcpy(before,pool,sizeof pool);
            assert(!install_effect(e,r,key,slot,flags));
            assert(!memcmp(before,pool,sizeof pool));
            ++guarded;
            continue;
        }
        assert(pick >= 4 && pick < 20);
        Entry *p = &gSoundEntries[pick];
        int ok = Sound_CanReplaceEntry(key,pick);
        if (!ok) ++denied;
        else if (Sound_ApplyPlayLimit((Obj_020353cc *)p,key)) { ok = 0; ++pending; }
        PcVoice *v = install_effect(e,r,key,slot,flags);
        assert((v != NULL) == ok);
        if (ok) {
            assert(v->state == pick && v->key == key);
            if (p->active >= 0) ++reused;
            else ++free_slots;
            if (p->active >= 0 && p->id != key) {
                Sound_UpdateEntryOrder(p,1);
                p->active = -1;
            }
            p->active = pick;
            p->flags = 0x4000;
            p->id = key;
            p->arg = id;
            p->slot = slot;
            if (slot >= 0 && limit == 1) { assert(pick == 4+slot); ++pinned; }
            if (slot >= 0 && limit > 1) ++shared;
            Sound_UpdateEntryOrder(p,0);
        }
        for (int i = 4; i < 20; ++i) {
            Entry *q = &gSoundEntries[i];
            Effect *a = &pool[i-4];
            assert(active_effect(a) == (q->active >= 0));
            if (q->active >= 0) {
                assert(a->voice.key == q->id && a->voice.flags == q->flags);
                assert(a->requested_slot == q->slot);
                if (ok) assert((int)a->age == q->age);
            }
        }
    }
    for (int i = 4; i < 20; ++i) release_slot(i);
    assert(!busy(NULL));
    Effect one = {.adpcm={silence,sizeof silence}};
    PcVoice *v = install_effect(one,records,0x9300000,-1,0x1401);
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
    assert(pinned && shared && guarded);
    printf("pinned %u shared %u guarded %u\n",pinned,shared,guarded);
    printf("mixed effects %u free %u reused %u priority refusals %u pending refusals\n",
           free_slots,reused,denied,pending);
}
