/* One resident EUR player. Observe its ARM9 commands, without an ARM7,
 * game data, device or clock. Only the list and IPC endpoints are stubs. */
#include "../pc/effect_audio.c"
#include <nnsys/fnd.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"Controls %d: %s\n",__LINE__,#x); return 1; } } while (0)
FndList gSndSeqPlayerPriorityList;
static SndSeqPlayer reference;
static int track_db;
void *NNS_FndGetNextListObject(void *list,void *object) {
    if (list!=&gSndSeqPlayerPriorityList) abort();
    return object ? NULL : &reference;
}
int SND_GetPlayerStatus(void) { return 1; }
int SND_IsFinishedCommandTag(unsigned tag) { (void)tag; return 1; }
void SND_SetPlayerVolume(int player,int level) { if (player || level>0) abort(); }
void SND_SetTrackVolume(int player,int mask,int level) {
    if (player || mask!=1) abort();
    track_db=level;
}
void SND_StartPreparedSeq(int player) { (void)player; abort(); }
void ShutdownPlayer(SndSeqPlayer *p) { (void)p; abort(); }
void ForceStopSeq(SndSeqPlayer *p) { (void)p; abort(); }

static int player_check(void) {
    SndPlayerGroup group={.volume=127};
    SndHandle handle={.player=&reference};
    reference=(SndSeqPlayer){.group=&group,.volume=127,.started=1};
    Sequence seq={0};
    Effect e={.sequence=&seq,.gain=127,.volume=127};
    int old_differences=0;
    for (unsigned initial=0;initial<128;initial++) {
        e.volume=reference.initialVolume=initial;
        for (unsigned level=0;level<128;level++) {
            NNS_SndPlayerMoveVolume(&handle,level,0);
            NNSi_SndPlayerMain();
            e.voice.gain=level;
            gain(&e.voice,0);
            CHECK(player_db(e.volume,(unsigned)e.gain)==reference.decibel);
            int sample=sequence_sample(16384,&e,127);
            CHECK(sample==channel_sample(16384,SND_CalcChannelVolume(reference.decibel)));
            old_differences+=sample!=(int)(16384.*level/127.*initial/127.);
        }
    }
    for (int level=0;level<128;level++) {
        Snd_SetHandleTrackVolume(&handle,1,level);
        CHECK(track_db==gSndVolumeTenthDb[level]);
        CHECK(sequence_sample(-16384,&e,level)==channel_sample(-16384,SND_CalcChannelVolume(track_db)));
    }
    /* Change target while the fader has a fractional position. */
    for (int i=0;i<12;i++) {
        if (i==0 || i==3) {
            int v=i ? 107 : 8;
            NNS_SndPlayerMoveVolume(&handle,v,7);
            e.voice.gain=v;
            gain(&e.voice,7);
        }
        NNSi_SndPlayerMain();
        step_controls(&e);
        CHECK(e.gain==(NNSi_SndFaderGet(&reference.fader)>>8));
    }
    printf("Player 16384, track 128, fader 12 OK. Linear impulse differences %d\n",old_differences);
    return 0;
}

/* Twenty-four channels sharing one synthetic single-sample bank.
 * No ambiguity about priority weighting: all tracks have equal priority. */
static int priority_check(void) {
    uint8_t bank[76]={0},wave[80]={0};
    bank[56]=1; bank[60]=1; bank[61]=64; bank[73]=64;
    wave[56]=1; wave[60]=64; wave[66]=1; wave[72]=1; wave[76]=16;
    Sequence a={.bank={bank,sizeof bank},.waves={{wave,sizeof wave}},.channel_priority=80};
    Sequence b=a;
    b.channel_priority=40;
    open_track(a.track,0);
    open_track(b.track,0);
    for (int i=0;i<CHANNELS;i++) CHECK(start_note(&a,a.track,0,127,1));
    CHECK(start_note(&b,b.track,0,127,1));
    for (int i=0;i<CHANNELS;i++) CHECK(channels[i].owner==&a);
    Effect e={.sequence=&a,.gain=127,.voice={.priority=95}};
    fade(&e.voice,2);
    CHECK(e.voice.priority==95 && a.channel_priority==0);
    CHECK(start_note(&b,b.track,0,127,1));
    release_channels(&a);
    int admitted=0;
    for (int i=0;i<CHANNELS;i++) admitted+=channels[i].owner==&b;
    CHECK(admitted==1);
    release_channels(&b);
    return 0;
}
/* Internal invariants only. The ARM9 reference does not implement the
 * ARM7 oscillator, so these checks make no claim about hardware rates. */
static int modulation_check(void) {
    Sequence seq={.master=127};
    Effect e={.sequence=&seq,.gain=127,.volume=127,.voice={.pause_gain=127,.pan={64<<8,64<<8,0,0}}};
    Track *t=seq.track;
    Sound_StartShortRamp(&t->level,127,0);
    open_track(t,0);
    Sound_SetFaderValue(&gSoundCategoryVolumes[0].ramp,127);
    const uint8_t pulse[]={64,0,0,0};
    t->mod_delay=1;
    t->mod_depth=64;
    t->mod_range=24;
    for (unsigned type=0; type<3; type++) {
        t->mod_type=type;
        Channel c={.owner=&seq,.track=t,.data={pulse,4},.length=4,.rate=PC_EFFECT_HZ,
                   .velocity=127,.stage=2,.envelope=1,.angle=1.5707963267948966};
        int l=0,r=0;
        sample_channel(&c,&e,&l,&r);
        CHECK(c.phase==1 && l==8064 && r==8192);
        c.age=PC_EFFECT_HZ;
        c.phase=0;
        if (type==1) c.angle=-c.angle;
        l=r=0;
        sample_channel(&c,&e,&l,&r);
        CHECK(c.phase==(type ? 1 : 2));
        if (type==0) CHECK(l==8064 && r==8192);
        if (type==1) CHECK(l<8064 && r<8192 && l>0 && r>0);
        if (type==2) CHECK(l<8064 && r>8192);
    }
    pitch(&e.voice,-64,4);
    for (int i=1;i<=4;i++) {
        step_controls(&e);
        CHECK(e.pitch==-16*i);
    }
    return 0;
}
int main(void) {
    CHECK(!modulation_check());
    CHECK(!player_check());
    CHECK(!priority_check());
    return 0;
}
