/* Hand-built memory archive of short diagnostic impulses. No game data. */
#include "effect_audio.h"
#include "game/sound_playback.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"audio %d: %s\n",__LINE__,#x); return 1; } } while (0)
static unsigned char archive[1280], header[56];
static void put(unsigned char *p, unsigned x) {
    for (int i = 0; i < 4; ++i) p[i] = x >> (8*i);
}
static unsigned char *chunk(unsigned n, const char *tag, unsigned at, unsigned size) {
    unsigned char *p = archive+at, *row = archive+268+16*n;
    put(row,at); put(row+4,size);
    memcpy(p,tag,4); put(p+8,size);
    memcpy(p+16,n==4 ? "HEAD" : "DATA",4);
    return p;
}
static void fixture(unsigned type, unsigned instrument) {
    memset(archive,0,sizeof archive);
    put(header,0x130); put(header+4,36); put(header+8,2+(1<<16));
    PcSoundRecord *rec = (void *)(header+20);
    rec[0].kind=1; rec[0].partner=255;
    rec[1].kind=4; rec[1].partner=255;
    rec[2].kind=3; rec[2].partner=0;  /* sub-index in SSAR */
    memcpy(archive,"SDAT",4); put(archive+8,sizeof archive);
    put(archive+24,64); put(archive+28,192); put(archive+32,256); put(archive+36,92);
    unsigned char *info=archive+64;
    memcpy(info,"INFO",4); memcpy(archive+256,"FAT ",4); put(archive+264,5);
    for (unsigned i=0;i<5;++i) {
        put(info+8+(i==4?7:i)*4,40+i*8);
        put(info+40+i*8,1); put(info+44+i*8,80+i*16);
        put(info+80+i*16,i);
    }
    info[86]=info[148]=127;
    unsigned char *s=chunk(0,"SSEQ",352,96);
    put(s+24,28);
    /* One key, an explicit bounded repeat, a subroutine and a wait. */
    const unsigned char commands[]={0xfe,1,0,0x81,0,0xd4,2,0x95,15,0,0,0xfc,0x80,1,0xff,
                                    64,127,1,0xfd};
    memcpy(s+28,commands,sizeof commands);
    s=chunk(1,"SSAR",448,64);
    put(s+24,44); put(s+28,1); s[38]=127;
    const unsigned char oneshot[]={0x81,0,64,127,1,0xff};
    memcpy(s+44,oneshot,sizeof oneshot);
    s=chunk(2,"SBNK",512,128);
    put(s+56,1); s[60]=instrument; s[61]=64;
    unsigned char *inst=s+64;
    if (instrument==16) { inst[0]=inst[1]=64; inst[2]=1; inst+=4; }
    if (instrument==17) { inst[0]=127; inst[8]=1; inst+=10; }
    inst[4]=64; inst[5]=inst[6]=inst[7]=inst[8]=127; inst[9]=64;
    s=chunk(3,"SWAR",640,128);
    put(s+56,1); put(s+60,64); s+=64;
    s[0]=type; s[1]=1; put(s+2,PC_EFFECT_HZ); s[6]=1; put(s+8,3);
    s[12]=64; s[13]=11; s[16]=31; s[17]=18;
    s=chunk(4,"STRM",768,512);
    put(s+20,80); s[26]=2; put(s+28,PC_EFFECT_HZ); put(s+36,204);
    put(s+40,104); put(s+44,1);
    for(int i=48;i<64;i+=4) put(s+i,204);
    memcpy(s+96,"DATA",4); put(s+100,416); s[104]=10; s[308]=20;
}
static int16_t pcm[4096], other[4096];
int main(void) {
    SoundRamp ramp;
    Sound_SetFaderValue(&ramp,30);
    CHECK(Sound_StartLinearRamp(&ramp,20,2));
    CHECK(Sound_StepLinearRamp(&ramp) && ramp.current==25*256);
    CHECK(Sound_StepLinearRamp(&ramp) && ramp.current==20*256);
    Sound_StartRamp(&ramp,40,1);
    CHECK(Sound_StepLinearRamp(&ramp) && ramp.current==40*256);
    Sound_SetRandomSeed(7);
    unsigned random=Sound_GetRandomValue();
    Sound_SetRandomSeed(7);
    CHECK(random==Sound_GetRandomValue() && Sound_GetRandomBelow(3)<3);
    for (int type=0;type<3;++type) for(int j=0;j<3;++j) {
        fixture(type,j ? j+15 : 1);
        CHECK(pc_effect_attach(archive,sizeof archive));
        CHECK(pc_sound_open(header,sizeof header,pc_audio_driver()));
        PcAudioInventory inv=pc_audio_inventory();
        CHECK(inv.sequences==1 && inv.compound==1 && inv.streams==1 && !inv.unavailable);
        CHECK(Sound_PlayMusic(0,1,0,0) && Sound_GetCurrentMusic()==0);
        CHECK(pc_audio_driver().busy_except(NULL));
        CHECK(Sound_SetTrackParam25(0,0) && Sound_SetTrackParam26(0,0));
        CHECK(pc_audio_stereo(pcm,1024)>450 && !Sound_GetStatus(0));
        int raw = type==0 ? 16384 : type==1 ? 2880 : 2867;
        CHECK(pcm[0]==(raw*63 >> 7) && pcm[1]==(raw >> 1) && pcm[460]);
        int impulse=pcm[0];
        CHECK(Sound_PlayMusic(0,1,0,0));
        CHECK(pc_audio_stereo(other,7)==7);
        pc_audio_stereo(other+14,1017);
        CHECK(!memcmp(pcm,other,2048*sizeof *pcm));
        CHECK(Sound_PlayMusic(0,1,0,0) && Sound_SetTempo(0,512));
        CHECK(Sound_SetPan(0,0,0) && Sound_SetPitch(0,-64,0,0));
        CHECK(pc_audio_stereo(pcm,12)==12 && pcm[0] && !pcm[1]);
        CHECK(Sound_RequestPauseOrResume(0,1,0,0,0) && Sound_GetStatus(0)==0x40);
        CHECK(!pc_audio_driver().busy_except(NULL));
        CHECK(!pc_audio_stereo(pcm,13) && !pcm[0]);
        CHECK(Sound_RequestPauseOrResume(0,0,0,0,0));
        CHECK(Sound_FadeChannelVolume(0,0,0,0));
        CHECK(pc_audio_stereo(pcm,23)==23 && !pcm[0]);
        CHECK(Sound_FadeChannelVolume(0,0x10001,127,0));
        CHECK(pc_audio_stereo(pcm,512)==310 && Sound_GetCurrentMusic()==-1);
        CHECK(Sound_PlayEffect(2,-1,0,1));
        CHECK(Sound_GetStatus(2)==8 && pc_audio_stereo(pcm,10)==10);
        CHECK(Sound_GetStatus(2)==3 && Sound_FadeOut(2,0));
        CHECK(!Sound_GetStatus(2));
        CHECK(Sound_PlayMusic(1,1,0,0) && !Sound_SetTempo(1,256));
        CHECK(pc_audio_stereo(pcm,205)==204 && pcm[0]==2560 && pcm[1]==5120);
        /* Sound_UpdateStreams pans each plane into both speakers. */
        const int stereo[][3]={{0,7680,0},{32,5080,2560},{96,1260,6400},{127,20,7640}};
        for (int k=0;k<4;k++) {
            CHECK(Sound_PlayMusic(1,1,0,0) && Sound_SetPan(1,stereo[k][0],0));
            CHECK(pc_audio_stereo(pcm,205)==204);
            CHECK(pcm[0]==stereo[k][1] && pcm[1]==stereo[k][2]);
        }
        const int gains[][2]={{0,0},{7,141},{32,640},{64,1280},{96,1940},{127,2560}};
        for (int k=0;k<6;k++) {
            CHECK(Sound_PlayMusic(1,1,0,0) && Sound_SetVolume(1,gains[k][0],0));
            CHECK(pc_audio_stereo(pcm,205)==204 && pcm[0]==gains[k][1]);
        }
        pc_audio_master(127,1);
        CHECK(Sound_PlayMusic(1,1,0,0) && pc_audio_stereo(pcm,205)==204);
        CHECK(pcm[0]==3840 && pcm[1]==3840);
        CHECK(Sound_GetPendingWork()==0);
        pc_audio_master(127,0);
        for (int i=0;i<8;i++) CHECK(Sound_PlayEffect(1,i,0,1)==21+i);
        CHECK(pc_audio_driver().busy_except(NULL));
        CHECK(Sound_GetPendingWork()==2 && pc_stream_milliseconds(20)==1);
        CHECK(pc_audio_stereo(pcm,205)==204 && pcm[0]==20480 && pcm[1]==32767);
        CHECK(Sound_SetCaptureEffect(0) && !Sound_PlayEffect(1,7,0,1));
        Sound_StopCaptureEffect();
        CHECK(!pc_capture_active());
        /* Independent impulses on two tracks, with a timed release. */
        const unsigned char pair[]={0x93,1,9,0,0,64,127,4,0xff,64,127,4,0xff};
        pc_sound_close(); pc_effect_detach();
        memcpy(archive+352+28,pair,sizeof pair);
        ((PcSoundRecord *)(header+20))->attr=0x40;
        CHECK(pc_effect_attach(archive,sizeof archive));
        CHECK(pc_sound_open(header,sizeof header,pc_audio_driver()));
        CHECK(Sound_PlayMusic(0,1,0,0));
        CHECK(pc_audio_stereo(other,1)==1 && other[0]==(2*impulse > 32767 ? 32767 : 2*impulse));
        CHECK(Sound_FadeOut(0,0) && Sound_PlayMusic(0,1,0,0));
        CHECK(Sound_SetPan(0,0,3) && pc_audio_stereo(other,1)==1);
        CHECK(other[0]==impulse+raw && other[1]==(raw >> 1));
        pc_sound_close(); pc_effect_detach();
        ((PcSoundRecord *)(header+20))->attr=0;
        CHECK(pc_effect_attach(archive,sizeof archive));
        CHECK(pc_sound_open(header,sizeof header,pc_audio_driver()));
        CHECK(Sound_PlayMusic(0,1,0,0) && pc_audio_stereo(other,1)==1);
        CHECK(Sound_SetVolume(0,32,1) && Sound_SetPan(0,127,1));
        pc_sound_update();
        CHECK(pc_audio_stereo(other,400)==400 && other[798]==0);
        CHECK(Sound_FadeOut(0,1) && Sound_GetStatus(0)==0x13);
        CHECK(Sound_SetVolume(0,127,0)); /* Cannot cancel the stop. */
        CHECK(pc_audio_stereo(other,400)==400 && Sound_GetStatus(0)==0x13);
        pc_sound_update();
        CHECK(!Sound_GetStatus(0) && Sound_GetCurrentMusic()==-1);
        /* During a crossfade the most recently started slot wins. */
        CHECK(Sound_PlayMusic(0,1,0,0));
        CHECK(pc_audio_stereo(other,1)==1);
        CHECK(Sound_PlayMusic(1,1,0,1));
        CHECK(pc_sound_select()>=0 && Sound_GetCurrentMusic()==1);
        CHECK(Sound_FadeOut(0x8f00004,0));
        CHECK(Sound_GetCurrentMusic()==-1);
        for (int mode=0;mode<4;++mode) {
            CHECK(Sound_SetCaptureEffect(mode) && Sound_PlayMusic(1,1,0,0));
            CHECK(pc_audio_stereo(other,1)==1);
            CHECK(pc_audio_stereo(other+2,204)==203);
            CHECK(other[0]==(mode==3 ? 3840 : 2560));
            CHECK(other[1]==(mode==3 ? 3840 : 5120));
            CHECK(other[2]==(mode==1 ? -1671 : 0) && other[3]==-other[2]);
            CHECK(other[4]==(mode==1 ? -889 : 0) && other[5]==-other[4]);
            CHECK(other[32]==(mode==2 ? 1063 : 0) && other[33]==(mode==2 ? 532 : 0));
            CHECK(other[34]==(mode==2 ? 217 : 0) && other[35]==(mode==2 ? 108 : 0));
        }
        CHECK(!pc_audio_errors());
        pc_sound_close(); pc_effect_detach();
    }
    /* A handle may receive a fade before its second track opens. */
    fixture(0,1);
    const unsigned char pair[]={0x93,1,9,0,0,64,127,16,0xff,64,127,16,0xff};
    memcpy(archive+352+28,pair,sizeof pair);
    CHECK(pc_effect_attach(archive,sizeof archive));
    CHECK(pc_sound_open(header,sizeof header,pc_audio_driver()));
    CHECK(Sound_PlayMusic(0,1,0,0) && Sound_FadeChannelVolume(0,1,0,0));
    CHECK(pc_audio_stereo(other,1)==1 && other[0]==8064 && other[1]==8192);
    Sound_FadeGlobalVolume(0,0,4);
    for (int i=0;i<4;i++) pc_sound_vblank();
    pc_sound_update();
    CHECK((gSoundCategoryVolumes[0].ramp.current>>8)==95);
    CHECK(pc_audio_stereo(other,1024)==1024);
    CHECK((gSoundCategoryVolumes[0].ramp.current>>8)==95);
    CHECK(Sound_FadeOut(0,2) && Sound_SetVolume(0,127,0));
    pc_sound_update();
    CHECK(Sound_GetStatus(0)==0x13);
    pc_sound_update();
    CHECK(!Sound_GetStatus(0) && Sound_GetCurrentMusic()==-1);
    pc_sound_close(); pc_effect_detach();
    /* Five output samples per input. The first and second control
     * ticks fall between the three diagnostic impulses. */
    fixture(0,1);
    put(archive+768+28,PC_EFFECT_HZ/5);
    for (int j=80;j<=160;j+=80) {
        archive[768+104+j]=10;
        archive[768+308+j]=20;
    }
    CHECK(pc_effect_attach(archive,sizeof archive));
    CHECK(pc_sound_open(header,sizeof header,pc_audio_driver()));
    CHECK(Sound_PlayMusic(1,1,0,0) && Sound_SetPan(1,0,2));
    CHECK(pc_audio_stereo(other,400)==400);
    pc_sound_update();
    CHECK(pc_audio_stereo(other+800,400)==400);
    pc_sound_update();
    CHECK(pc_audio_stereo(other+1600,224)==220);
    CHECK(other[0]==2560 && other[1]==5120 && other[8]==2560 && !other[10]);
    CHECK(other[800]==5080 && other[801]==2560 && other[1600]==7680 && !other[1601]);
    pc_audio_master(63,0);
    CHECK(Sound_PlayMusic(1,1,0,0) && pc_audio_stereo(other,1024)==1020);
    CHECK(other[0]==2560*63/127 && other[1]==5120*63/127);
    pc_sound_close(); pc_effect_detach();
    /* A single, non-looping ADPCM impulse through the fast reader. */
    fixture(2,1);
    archive[640+65]=0;
    archive[448+48]=0;
    put(archive+268+16+4,52); put(archive+448+8,52);
    CHECK(pc_effect_attach(archive,sizeof archive));
    CHECK(pc_sound_open(header,sizeof header,pc_audio_driver()));
    CHECK(pc_audio_inventory().simple==1);
    CHECK(Sound_PlayEffect(2,-1,0,1));
    CHECK(pc_effect_mix(other,32)==24 && other[0]==((2867*63 >> 7)+(2867 >> 1))/2);
    CHECK(!Sound_GetStatus(2));
    pc_sound_close(); pc_effect_detach();
    ((PcSoundRecord *)(header+20))[2].attr=0x40;
    CHECK(pc_effect_attach(archive,sizeof archive));
    CHECK(pc_sound_open(header,sizeof header,pc_audio_driver()));
    CHECK(Sound_PlayEffect(2,-1,0,1) && Sound_SetPan(2,0,0));
    CHECK(pc_audio_stereo(other,32)==24 && other[0]==(2867*63 >> 7) && other[1]==1433);
    pc_sound_close(); pc_effect_detach();
    /* The direct mono reader obeys the same service clock. */
    CHECK(pc_effect_attach(archive,sizeof archive));
    CHECK(pc_sound_open(header,sizeof header,pc_effect_driver()));
    CHECK(Sound_PlayEffect(2,-1,0,1));
    CHECK(pc_effect_mix(other,1)==1);
    CHECK(Sound_FadeOut(2,1) && pc_effect_mix(other,7)==7);
    pc_sound_update();
    CHECK(!pc_effect_mix(other,16) && !Sound_GetStatus(2));
    pc_sound_close(); pc_effect_detach();
    puts("Synthetic audio: 3 formats x 3 bank layouts, loops, split buffers, tempo, pause, pan, track gain, SSAR and STRM OK");
}
