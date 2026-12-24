// EUR slot layout with a 32-bit handle token. Only named fields are accessed.
#include <stddef.h>
#include <math.h>
typedef struct {
    unsigned pad,handle,reserved;
    anim_020385f8_t anim;
    short base;
    unsigned char gap[26];
    unsigned id;
    unsigned char gap2[48];
    unsigned short flags;
    signed char state;
    unsigned char gap3[5],mode,gap4[3];
    unsigned short alias,end;
} Effect;
_Static_assert(sizeof(Effect)==120 && offsetof(Effect,anim)==12 &&
    offsetof(Effect,id)==52 && offsetof(Effect,flags)==104 &&
    offsetof(Effect,mode)==112 && offsetof(Effect,alias)==116,"EUR effect");
static Effect gSoundEntries[28];
static int initialized;
static struct { unsigned samples,ticks,timer; } clocks[28];
extern int trigger_missing(const char *);
static void NNS_SndPlayerSetTrackPitch(unsigned *handle,unsigned mask,int pitch) {
    unsigned i=*handle-1;
    if (i>=28 || mask!=65535 || pitch< -6144 || pitch>6144) {
        trigger_missing("effect pitch range");
        return;
    }
    unsigned timer=waves[gSoundEntries[i].alias].timer*exp2(-pitch/768.);
    clocks[i].timer=timer<16?16:timer>65535?65535:timer;
}
