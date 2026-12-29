/* Single-threaded delivery of VBlank callbacks and EUR palette publication. */
#include "over/game/ov022_core.h"
#include "duel_video.h"
#include <nitro/gx.h>
#include <stdio.h>
#include <string.h>
extern void OS_InitTick(void);
extern unsigned long long OS_GetTick(void);
extern int G2d_ReserveSpriteSlots(SpriteManager *,u16,u16,int);
extern void NNS_G2dInitOamManagerModule(void);
extern unsigned char gOv002_DuelScene[], host_io[8192];
extern unsigned char host_main_bg_ext[2][32768],host_sub_bg_ext[32768];
#define CHECK(x) do { if(!(x)){fprintf(stderr,"blank %d: %s\n",__LINE__,#x);return 1;} } while(0)
static unsigned calls;
static int seen_blanks;
static unsigned seen_flags;
static void observe_irq(void) {
    seen_blanks = gSharedState.vblanks;
    seen_flags = gSharedState.interruptFlags;
}

static int shared_clock(void) {
    pc_reset_vblank_clock();
    gSharedState.interruptFlags = 4;
    VBlank_SetCallback(observe_irq);
    pc_vblank();
    CHECK(seen_blanks == 1 && seen_flags == 5);
    /* Ov002_StartDuelScene discards time spent loading before the board. */
    gSharedState.vblanks = 0;
    pc_vblank();
    CHECK(seen_blanks == 1);
    pc_finish_vblank_wait();
    CHECK(!gSharedState.extraFrames && !gSharedState.vblanks && !gSharedState.interruptFlags);

    /* Independent wait lengths from the upload and victory traces. */
    const int waits[] = {4, 2, 1};
    for (unsigned i = 0; i < sizeof waits / sizeof *waits; ++i) {
        int frame = gSharedState.frame;
        unsigned play = gSave.playTime;
        for (int j = 1; j <= waits[i]; ++j) {
            pc_vblank();
            CHECK(seen_blanks == j && seen_flags == 1 && gSharedState.frame == frame);
        }
        pc_finish_vblank_wait();
        CHECK(gSharedState.frame == frame + 1 && gSharedState.extraFrames == waits[i] - 1);
        CHECK((unsigned)gSave.playTime == play + waits[i]);
        CHECK(!gSharedState.interruptFlags && !gSharedState.vblanks);
    }
    VBlank_ClearCallback();
    return 0;
}
static void second(void) { calls=10*calls+2; VBlank_ClearCallback(); }
static void first(void) { calls=10*calls+1; VBlank_SetCallback(second); }
static int timers(void) {
    pc_reset_vblank_clock();
    CHECK(OS_GetTick()==0);
    VBlank_SetCallback(first);
    Os_WaitForVBlank();
    CHECK(calls==1);
    Os_WaitForVBlank();
    CHECK(calls==12);
    Os_WaitForVBlank();
    CHECK(calls==12 && !OS_GetTick());
    gSave.playTime=0xfffffff0u;
    gSharedState.frame=100;
    pc_finish_vblank_wait();
    CHECK(gSharedState.extraFrames==2 && gSharedState.frame==101 && gSave.playTime==0xfffffff3u);
    unsigned elapsed=0;
    for (unsigned k=0;k<256;k++) {
        unsigned n=1+(k%17);
        OS_InitTick();
        for (unsigned j=0;j<n;j++) {
            Os_WaitForVBlank();
            elapsed++;
            CHECK(OS_GetTick()==(unsigned long long)elapsed*263*2130/64);
        }
        pc_finish_vblank_wait();
        CHECK(gSharedState.extraFrames==(int)n-1 && gSharedState.frame==(int)k+102);
        CHECK(gSave.playTime==0xfffffff3u+elapsed && calls==12);
    }
    return 0;
}
static int transfers(void) {
    unsigned char src[0xc8],expected[8192];
    const unsigned destinations[]={0x20,0x30,0x1020,0x1030};
    VBlank_SetCallback(Ov002_ApplyDuelTransformsOnVBlank);
    for (unsigned mask=0;mask<16;mask++) {
        memset(host_io,0x35,sizeof expected);
        memset(expected,0x35,sizeof expected);
        memset(src,0xab,sizeof src);
        for (unsigned i=0;i<4;i++) {
            unsigned off=0x88+16*i;
            unsigned words[]={mask&(1u<<i),0xd102+i,0xa5000000u+mask,0x1234+i};
            memcpy(src+off,words,16);
            if (words[0]) memcpy(expected+destinations[i],words,16);
        }
        memcpy(gOv002_DuelScene,src,sizeof src);
        for (unsigned i=0;i<4;i++) memset(src+0x88+16*i,0,4);
        pc_vblank();
        CHECK(!memcmp(host_io,expected,sizeof expected));
        CHECK(!memcmp(gOv002_DuelScene,src,sizeof src));
        memset(host_io,0,sizeof expected);
        pc_vblank();
        CHECK(!memcmp(host_io,(unsigned char[8192]){0},8192));
    }
    VBlank_ClearCallback();
    return 0;
}
static int game_over(void) {
    GameOver *g=&gOv022_GameOver;
    for (int l=0;l<LANGUAGES;l++) {
        gSave.language=l;
        const Message *m=gOv022_Messages+l;
        int width=0;
        CHECK(m->length>=1 && m->length<=13);
        for (int i=0;i<m->length;i++) {
            int id=m->letters[i];
            CHECK(id==SPACE || (id>=0 && id<30));
            width+=id==SPACE ? 8 : gOv022_LetterWidths[id];
        }
        for (int out=0;out<2;out++) for (int n=1;n<=40;n++) {
            g->fadeLength=g->timer=n*4096;
            for (int j=n-1;j>=0;j--) {
                int done=out ? Ov022_FadeOutGameOver() : Ov022_FadeInGameOver();
                CHECK(g->timer==j*4096 && done==(j==0));
                int magnitude=out ? 16-j*16/n : j*16/n;
                u16 top,bottom;
                memcpy(&top,host_io+108,2);
                memcpy(&bottom,host_io+4204,2);
                CHECK(top==bottom && (top&31)==magnitude && (!magnitude || (top>>14)==2));
            }
            CHECK(!g->fadeLength && g->messageWidth==width);
        }
    }
    NNS_G2dInitOamManagerModule();
    for (int i=0;i<2;i++) CHECK(G2d_ReserveSpriteSlots(&g->screens[i].manager,0,128,i));
    GX_SetBankForBGExtPltt(VRAM_F|VRAM_G);
    GX_SetBankForSubBGExtPltt(VRAM_H);
    VBlank_SetCallback(Ov022_VBlank);
    for (int i=0;i<512;i++) g->colours[i/256][i%256]=(i*239)&32767;
    for (int level=0;level<=256;level++) {
        Ov022_SetBackgroundSaturation(level);
        CHECK(g->coloursChanged);
        pc_vblank();
        CHECK(!g->coloursChanged);
        CHECK(!memcmp(host_main_bg_ext[1]+16384,g->shownColours[UPPER],512));
        CHECK(!memcmp(host_sub_bg_ext+16384,g->shownColours[LOWER],512));
        memset(host_main_bg_ext[1]+16384,0x73,512);
        memset(host_sub_bg_ext+16384,0x84,512);
        pc_vblank();
        for (int j=0;j<512;j++) CHECK(host_main_bg_ext[1][16384+j]==0x73 && host_sub_bg_ext[16384+j]==0x84);
    }
    VBlank_ClearCallback();
    return 0;
}
int main(void) {
    CHECK(!shared_clock() && !timers() && !transfers() && !game_over());
    puts("256 VBlank intervals, 16 publication masks, 9840 fade steps, 257 paired palettes OK");
    return 0;
}
