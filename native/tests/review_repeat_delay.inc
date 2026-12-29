/* One silent record at a time, with the real manager and resident allocator. */
#undef NDEBUG
#include <assert.h>
#include "effect_audio.c"
#define resolve resolve_sound
#include "sound.c"
#undef resolve

/* BLANK */
typedef struct { unsigned short original; signed char delay; } Timer;
static void eur_update(Timer *p) {
    int i;
    /* STEP */
}
static int eur_repeat(Timer *entry, const unsigned char *def) {
    int iscard = 1, original = 1;
    /* REQUEST */
    return 1;
}

static PcVoice *silent(const PcSoundRecord *r, unsigned key, int slot, int value, int flags) {
    static const unsigned char silence[128];
    Effect fresh = {.adpcm={silence,sizeof silence}};
    assert(!value);
    return install_effect(fresh,r,key,slot,flags);
}
static void check(int byte, unsigned ticks, PcSoundRecord *r) {
    Timer timer = {1,(signed char)byte};
    PcVoice *v = &pool[0].voice;
    assert(v->state == 4 && v->key == 0x9300001);
    v->repeat_delay = timer.delay;
    sound.elapsed = gSound.f_6 = ticks;
    int accepted = eur_repeat(&timer,(const unsigned char *)r);
    assert(Sound_PlayEffect(1,0,0,1) == 5*accepted);
    assert(v->repeat_delay == timer.delay);
    eur_update(&timer);
    pc_sound_update();
    assert(v->repeat_delay == timer.delay && !pc_sound_elapsed() && !gSound.f_6);
}
int main(void) {
    struct { uint32_t header[5]; PcSoundRecord records[3]; } data = {
        .header={0x130,36,3u<<16,0,0},
        .records={{0},{.kind=3},{.kind=3,.attr=1}}
    };
    PcSoundDriver driver=pc_effect_driver();
    driver.load=silent;
    Sound_CountVBlank();
    pc_sound_vblank();
    assert(!pc_sound_elapsed() && !gSound.f_6);
    assert(pc_sound_open(&data,sizeof data,driver));
    gSound.f_12=0xc000;
    for (unsigned i=0;i<65536;i++) {
        pc_sound_vblank();
        Sound_CountVBlank();
        assert(pc_sound_elapsed()==gSound.f_6);
    }
    assert(!pc_sound_elapsed());
    assert(Sound_PlayEffect(1,0,0,1)==5);
    PcSoundRecord *r = &data.records[1];
    unsigned n=0;
    for (int attr=0;attr<16;attr++) {
        r->attr=attr;
        for (int byte=-128;byte<128;byte++)
            for (unsigned ticks=0;ticks<=32;ticks++,n++) check(byte,ticks,r);
    }
    for (unsigned ticks=0;ticks<65536;ticks++,n++) check(30,ticks,r);
    /* A replacement does not inherit the previous key's timer. */
    assert(pool[0].voice.repeat_delay>0);
    assert(Sound_PlayEffect(2,0,0,1)==5 && !Sound_PlayEffect(2,0,0,1));
    pc_sound_vblank();
    pc_sound_update();
    assert(!Sound_PlayEffect(2,0,0,1));
    pc_sound_vblank();
    assert(Sound_PlayEffect(2,0,0,1)==5);
    pc_sound_close();
    assert(!pc_sound_elapsed() && n==200704);
    printf("repeat delay %u decisions and updates, 65536 VBlanks\n",n);
}
