/* No audio data or device. Compare the original commands at the driver boundary. */
#include "sound.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"voices:%d %s\n",__LINE__,#x); return 1; } } while (0)
#define Sound_GetStatus eur_status
#define Sound_FindEntry lookup_status
#include "../../src/main/Sound_GetStatus.c"
#undef Sound_FindEntry
#undef Sound_GetStatus
#define Sound_SetPitch eur_pitch
#define Sound_FindEntry lookup_pitch
#include "../../src/main/Sound_SetPitch.c"
#undef Sound_FindEntry
#undef Sound_SetPitch
#define Sound_GetCurrentMusic eur_current
#include "../../src/main/Sound_GetCurrentMusic.c"
#undef Sound_GetCurrentMusic

static PcVoice voices[28];
static ent_02037be4_t status;
static ent_020380dc_t pitch;
static struct s37b34 song;
static int present, current=-1, next_effect=4;
static int requested, duration, moved, driver_slot;
static unsigned fades, gains;
static void capture(int value,int ticks) {
    if (moved++) abort();
    requested=value;
    duration=ticks;
}
ent_02037be4_t *lookup_status(int id) {
    if (id!=999) abort();
    return present ? &status : NULL;
}
ent_020380dc_t *lookup_pitch(int id) {
    if (id!=999) abort();
    return present ? &pitch : NULL;
}
void *Sound_GetCurrentMusicEntry(void) {
    return current<0 ? NULL : &song;
}
int Sound_StartLinearRamp(void *obj,int target,int frames) {
    if (obj!=&pitch.anim) abort();
    capture(target,frames);
    return 1;
}
void NNS_SndPlayerSetTrackPitch(void **handle,unsigned mask,int value) {
    if (handle!=&pitch.handle || mask!=65535) abort();
    capture(value,0);
}
static void on_pitch(PcVoice *v,int value,unsigned frames) {
    if (v!=voices+driver_slot) abort();
    capture(value,frames);
}
static PcVoice *load(const PcSoundRecord *rec,unsigned key,int slot,int value,int flags) {
    (void)value;
    (void)flags;
    if (!rec) abort();
    int i=slot<0 ? next_effect++ : slot&3;
    if (i>=28) abort();
    voices[i]=(PcVoice){.state=i,.key=key,.move_pitch=on_pitch};
    return voices+i;
}
static PcVoice *defer(int slot,unsigned key,int value,int flags) {
    (void)slot; (void)key; (void)value; (void)flags;
    abort(); /* The test allocates only directly available voices. */
}
static void fade(PcVoice *v,int frames) {
    if (frames && frames!=31) abort();
    if (frames) fades |= 1u<<(v-voices);
}
static void gain(PcVoice *v,int frames) {
    if (frames!=13) abort();
    gains |= 1u<<(v-voices);
}
static int busy(const PcVoice *except) {
    for(int i=0;i<28;i++) if (voices+i!=except && voices[i].key && voices[i].state>=0) return 1;
    return 0;
}
static int check_queries(void) {
    unsigned statuses=0, pitches=0;
    for (int i=0;i<28;i++) {
        PcVoice *v=voices+i;
        driver_slot=i;
        v->alias=999;
        present=1;
        for (unsigned f=0;f<65536;f++) {
            for (unsigned m=2;m<=3;m++) {
                v->flags=status.flags=f;
                v->mode=status.mode=m;
                CHECK(Sound_GetStatus(999)==eur_status(999));
                statuses++;
            }
        }
        for (unsigned k=0;k<16;k++) for (int mask=0;mask<4;mask++)
        for (int relative=0;relative<=1;relative++) for (int j=0;j<3;j++) {
            int frames=j==2 ? 65535 : j;
            v->flags=pitch.flags=mask<<13;
            v->pitch=pitch.base=-149;
            v->key=pitch.id=(v->key&~0xf00000u)|(k<<20);
            moved=requested=duration=0;
            int result=eur_pitch(999,94,frames,relative);
            int count=moved, value=requested, ticks=duration;
            moved=requested=duration=0;
            CHECK(Sound_SetPitch(999,94,frames,relative)==result);
            CHECK(v->pitch==pitch.base && count==moved && value==requested && ticks==duration);
            pitches++;
        }
        present=0;
        v->state=-1;
        CHECK(Sound_GetStatus(999)==eur_status(999));
        CHECK(Sound_SetPitch(999,1,1,1)==eur_pitch(999,1,1,1));
        v->state=i;
        v->alias=0;
    }
    printf("%u status and %u pitch comparisons\n",statuses,pitches);
    return 0;
}
static int check_groups(PcSoundRecord *records) {
    /* EUR group membership by key bits 24..25. For mode 5 the two
     * commands test different attributes at record byte seven. */
    const unsigned fade_classes[]={1,2,8,10,15,10};
    const unsigned gain_classes[]={5,2,8,10,15,10};
    for (int round=0;round<128;round++) for (int m=0;m<6;m++) {
        unsigned want_fade=0,want_gain=0,changed=0;
        for (int i=0;i<28;i++) {
            PcVoice *v=voices+i;
            int bits=(round+i)&127;
            int cls=bits&3, kind=(bits&16)?5:4;
            int attr=((bits&4)?16:0)|((bits&8)?128:0);
            records[i].attr=attr;
            v->key=0x8000000|(cls<<24)|(kind<<20)|i;
            v->flags=(bits&32)?0x2000:0;
            v->state=(bits&64)?-1:i;
            v->gain=9;
            if (v->state<0) continue;
            if ((fade_classes[m]&(1<<cls)) && (m!=5 || !(attr&16))) want_fade|=1u<<i;
            if ((gain_classes[m]&(1<<cls)) && (m!=5 || (attr&128))) {
                changed|=1u<<i;
                if (kind==5 || !v->flags) want_gain|=1u<<i;
            }
        }
        gains=fades=0;
        CHECK(Sound_FadeOut(0x8f00000+m,31) && fades==want_fade);
        CHECK(Sound_SetVolume(0x8f00000+m,83,13) && gains==want_gain);
        for (int i=0;i<28;i++) CHECK(voices[i].gain==((changed&(1u<<i))?83:9));
    }
    unsigned all=0;
    for (int i=0;i<28;i++) {
        voices[i].state=i;
        voices[i].alias=999;
        voices[i].flags=0;
        all |= 1u<<i;
    }
    for (int i=0;i<28;i++) {
        fades=gains=0;
        CHECK(Sound_FadeOut(999,31) && fades==all);
        CHECK(Sound_SetVolume(0x8000000|999,83,13) && gains==(1u<<i));
        voices[i].state=-1;
        all &= ~(1u<<i);
    }
    CHECK(!Sound_FadeOut(999,31) && !Sound_SetVolume(999,83,13));
    return 0;
}
int main(void) {
    struct { unsigned header[5]; PcSoundRecord records[28]; } data={{0x130,28*12,28,0,0},{{0}}};
    PcSoundDriver observer={load,fade,defer,busy,gain};
    CHECK(!Sound_PlayEffect(4,-1,0,1) && !Sound_PlayMusic(1,0,0,0));
    CHECK(!pc_sound_open(&data,19,observer));
    CHECK(!Sound_PlayEffect(4,-1,0,1) && !Sound_PlayMusic(1,0,0,0));
    CHECK(pc_sound_open(&data,sizeof data,observer));
    CHECK(Sound_GetCurrentMusic()==eur_current());
    for (int i=0;i<4;i++) {
        current=3-i;
        CHECK(Sound_PlayMusic(i,0x2800,0,0)==current+1);
        for (unsigned key=0;key<65536;key++) {
            voices[current].key=song.f_34=0x8200000|key;
            CHECK(Sound_GetCurrentMusic()==eur_current());
        }
    }
    for (int i=4;i<28;i++) CHECK(Sound_PlayEffect(i,-1,0,1)==i+1);
    CHECK(!check_queries());
    CHECK(!check_groups(data.records));
    pc_sound_close();
    CHECK(!Sound_PlayEffect(4,-1,0,1) && !Sound_PlayMusic(1,0,0,0));
    CHECK(Sound_GetCurrentMusic()==-1);
    puts("28 voices, 262144 current IDs, 768 groups, 28 alias collisions");
    return 0;
}
