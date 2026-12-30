/* Private mixer contracts, no production hooks or game data. */
#include "../pc/effect_audio.c"
#include "game/capture_history.h"
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"DSP %d: %s\n",__LINE__,#x); return 1; } } while (0)
/* Use the EUR callbacks directly, including their original loop types. */
#include "../../src/main/Snd_ApplyStereoDifference.legacy_sp3.c"
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsign-compare"
#include "../../src/main/Snd_ApplyDelayedCrossfeed.legacy_sp3.c"
#pragma GCC diagnostic pop

static int capture_check(int mode) {
    enum { BLOCK = 1536, N = 2*BLOCK };
    static int16_t l[N], r[N], data[2*N];
    /* High differential impulses and feedback at and across the block edge. */
    for (unsigned i=0; i<N; ++i) {
        data[2*i] = l[i] = i%7 ? 31000 : -30000;
        data[2*i+1] = r[i] = i%5 ? -31000 : 29000;
    }
    CaptureEffectState echo = {0};
    struct { unsigned char pad[24]; int history[2]; } diff = {0};
    for (int i=0; i<N; i+=BLOCK) {
        if (mode == 1) Snd_ApplyStereoDifference(l+i,r+i,2*BLOCK,&diff);
        else Snd_ApplyDelayedCrossfeed(l+i,r+i,2*BLOCK,&echo);
    }
    static const unsigned cuts[] = {1,23,2,256,509,367,368};
    unsigned char dummy = 0;
    archive = (Span){&dummy,1};
    CHECK(Sound_SetCaptureEffect(mode));
    for (unsigned i=0,j=0; i<N; ++j) {
        unsigned n = cuts[j % (sizeof cuts/sizeof *cuts)];
        if (n>N-i) n=N-i;
        filter_at_scale(data+2*i,n,CAPTURE_NUM);
        i+=n;
    }
    int bad = 0;
    for (unsigned i=0; i<N; ++i)
        bad += data[2*i]!=l[i] || data[2*i+1]!=r[i];
    printf("Capture %d: %d / %d pairs differ\n",mode,bad,N);
    NNS_SndCaptureStopEffect();
    archive = (Span){0};
    return bad != 0;
}

/* Internal envelope and LFO behaviour, not a DS timing reference. */
static int channel_check(void) {
    Sequence seq = {.master=127};
    Track *t = seq.track;
    Sound_StartShortRamp(&t->level,127,0);
    open_track(t,0);
    Sound_SetFaderValue(&gSoundCategoryVolumes[0].ramp,127);
    Effect e = {.volume=127,.gain=127,.voice={.pause_gain=127,.pan={64<<8,64<<8,0,0}}};
    const uint8_t pulse[] = {64,0,0,0};
    Channel c = {.owner=&seq,.track=t,.data={pulse,4},.length=4,.rate=PC_EFFECT_HZ,
                 .velocity=127,.attack=.5,.decay=.25,.sustain=.5,.release=.25};
    int l=0,r=0;
    sample_channel(&c,&e,&l,&r);
    CHECK(l==4032 && r==4096 && c.phase==1);
    for (int i=0;i<3;i++) sample_channel(&c,&e,&l,&r);
    CHECK(c.stage==2 && c.envelope==.5 && c.phase==4);
    t->mod_type=2; t->mod_range=64; t->mod_depth=64;
    c.angle=1.5707963267948966;
    l=r=0;
    sample_channel(&c,&e,&l,&r);
    CHECK(l==1984 && r==6144 && c.phase==1);
    c.stage=3;
    sample_channel(&c,&e,&l,&r);
    CHECK(c.owner && c.envelope==.25);
    sample_channel(&c,&e,&l,&r);
    CHECK(!c.owner);
    return 0;
}

/* One impulse across a host write boundary. The first return has
 * opposite sign on the right in difference mode and crosses in mode 2. */
static int timing_check(int mode) {
    enum { N = 4096 };
    static int16_t block[N*2], baseline[N*2];
    const unsigned chunks[] = {4096,1,7,23,24,256,367,368,509};
    unsigned char dummy = 0;
    archive = (Span){&dummy,1};
    for (unsigned j=0; j<sizeof chunks/sizeof *chunks; ++j) {
        memset(block,0,sizeof block);
        block[0]=32000;
        /* Also exercise saturation and feedback across capture boundaries. */
        for (int i=1000;i<1100;i++) {
            block[2*i]=31000;
            block[2*i+1]=i%3 ? 30000 : -30000;
        }
        CHECK(Sound_SetCaptureEffect(mode));
        for (unsigned k=0;k<N;) {
            unsigned n=chunks[j] > N-k ? N-k : chunks[j];
            filter_stereo(block+2*k,n);
            k+=n;
        }
        if (!j) memcpy(baseline,block,sizeof block);
        CHECK(!memcmp(block,baseline,sizeof block));
        NNS_SndCaptureStopEffect();
    }
    int total=0,moment=0;
    for (int i=1;i<=(mode==1 ? 2 : 24);i++) {
        int value=baseline[2*i+1]*(mode==1 ? -1 : 1);
        total+=value;
        moment+=i*value;
    }
    CHECK(total==(mode==1 ? 32000 : 8000));
    const int divider=(0xffb0ff/32000+16)&~31;
    double target=(mode==1 ? 2 : 24)*(double)divider/0xffb0ff;
    double seconds=(double)moment/(total*PC_EFFECT_HZ);
    printf("Mode %d, 9 blocks, %.6f us vs %.6f us, error %+.6f us\n",
           mode,seconds*1e6,target*1e6,(seconds-target)*1e6);
    /* Half a quantisation unit in the second tap is the maximum
     * rounding error on the first moment of this two-tap impulse. */
    CHECK(fabs(seconds-target)*total*PC_EFFECT_HZ <= 0.5);
    archive=(Span){0};
    return 0;
}

static int clock_check(void) {
    unsigned char dummy = 0;
    archive=(Span){&dummy,1};
    CHECK(Sound_SetCaptureEffect(2));
    uint64_t measured=0, period=(uint64_t)CAPTURE_FRAMES*HOST_SCALE;
    for (int i=0;i<600;i++) {
        uint64_t before=capture_phase;
        pc_audio_silent_tick();
        uint64_t elapsed=(capture_phase+period-before)%period;
        CHECK(elapsed%CAPTURE_NUM==0);
        measured+=elapsed/CAPTURE_NUM;
        CHECK(measured==(i+1ULL)*560190*PC_EFFECT_HZ/33513982);
    }
    uint64_t expected=600ULL*560190*PC_EFFECT_HZ;
    uint64_t pairs=expected/33513982;
    CHECK(silent_phase==expected%33513982);
    CHECK(capture_pos==pairs%24);
    CHECK(capture_phase==pairs*CAPTURE_NUM%((uint64_t)CAPTURE_FRAMES*HOST_SCALE));
    printf("600 logical ticks: %u stereo pairs, remainder %u\n",
           (unsigned)measured,(unsigned)silent_phase);
    pc_effect_detach();
    return 0;
}

int main(void) {
    CHECK(!timing_check(1) && !timing_check(2) && !clock_check());
    CHECK(!channel_check());
    int bad = capture_check(1);
    bad |= capture_check(2);
    CHECK(!bad);
    int input[] = {-32768,-16385,-129,-1,1,129,16385,32767};
    for (unsigned i=0;i<sizeof input/sizeof *input;i++) {
        for (int p=0;p<128;p++) {
            int l=0,r=0,v=input[i];
            pan_sample(v,p,&l,&r);
            CHECK(l==(int)floor(v*(p ? (127-p)/128. : 1)));
            CHECK(r==(int)floor(v*(p==127 ? 1 : p/128.)));
        }
    }
    /* Aggregate fingerprints from the local DS oracle. See audio-fidelity.md.
     * Hash each signed sample as a single 16-bit value, not host bytes. */
    uint32_t hash = 2166136261u;
    const int initial[] = {-32768,0,32767};
    for (int j=0;j<3;j++) for (uint8_t code=0;code<16;code++) {
        for (int k=0;k<89;k++) {
            int value=initial[j],idx=k;
            decode((Span){&code,1},0,&value,&idx);
            hash = (hash ^ (uint16_t)value)*16777619u;
            hash = (hash ^ (unsigned)idx)*16777619u;
        }
    }
    CHECK(hash==0x2943f0feu);
    hash = 2166136261u;
    for (unsigned v=0;v<=127;v++) {
        unsigned vol=stream_volume(127,v);
        for (int x=-128;x<=127;x++)
            hash = (hash ^ (uint16_t)stream_sample((int8_t)x,vol))*16777619u;
    }
    CHECK(hash==0x8fc67105u);
    const unsigned char codes[] = {0x7f,0x88};
    int sample = 0,index = 0;
    decode((Span){codes,2},0,&sample,&index);
    CHECK(sample==-13 && index==8);
    decode((Span){codes,2},1,&sample,&index);
    CHECK(sample==17 && index==16);
    index=88; sample=-32767;
    decode((Span){codes,2},2,&sample,&index);
    CHECK(sample==-32768 && index==87);
    Effect a={.streaming=1,.age=2,.requested_slot=-1,.voice={.priority=4,.key=1}};
    Effect b={.streaming=1,.age=1,.requested_slot=-1,.voice={.priority=6,.key=2}};
    Effect *slots[]={&a,&b};
    PcSoundRecord rec={.priority=5};
    CHECK(effect_slot(slots,2,&rec,3,-1,0)==-1);
    CHECK(effect_slot(slots,2,&rec,1,-1,0)==0);
    rec.priority=6;
    CHECK(effect_slot(slots,2,&rec,3,-1,0)==1);
    b.voice.state=-1;
    CHECK(effect_slot(slots,2,&rec,3,-1,0)==1);
    puts("Signed pan, ADPCM and priority OK");
    return 0;
}
