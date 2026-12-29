#include "game/ov018_core.h"
#include "resources.h"
#include "card.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);} }while(0)
static int present,reads,clears,music,events;
static void (*callback)(void);
static int has_save(void){return present;}
static int read_save(void){reads++;return 1;}
static int clear_save(void){clears++;return 1;}
static int audio(int n){events=events*3u+(unsigned)n;return 1;}
static void install(void (*p)(void)){callback=p;}
#define Save_Exists has_save
#define Save_Read read_save
#define Save_DeleteAll clear_save
#define Sound_SetCaptureEffect audio
#define VBlank_SetCallback install
#define VBlank_ClearCallback() install(NULL)
#define Sound_PlayEffect(a,b,c,d) audio(a)
#define Sound_PlayMusic(a,b,c,d) audio(a)
#define Sound_FadeOut(a,b) audio(b)
#define Sound_GetCurrentMusic current_music
static int current_music(void){return music;}
#include "pc/title/ov018_title.c"
static AnimationControl unused;
#define NNS_G2dInitImageProxy eur_image
#define NNS_G2dInitImagePaletteProxy eur_palette
#include "../src/main/NNS_G2dInitImageProxy.c"
#include "../src/main/NNS_G2dInitImagePaletteProxy.c"
static int gOv018_ImageProxy[9],gOv018_PaletteProxy[5];
static PcCellParts raw_cell(Title *title,unsigned index){
    const u8 *p=(const u8 *)title->loaded[0]+24;
    unsigned short count,flags,n;
    unsigned base,off;
    memcpy(&count,p,2);
    memcpy(&flags,p+2,2);
    memcpy(&base,p+4,4);
    unsigned stride=(flags&1)?16:8;
    CHECK(index<count && base+stride*count<=duel_block_length(title->loaded[0])-24);
    const u8 *row=p+base+stride*index;
    memcpy(&n,row,2);
    memcpy(&off,row+4,4);
    CHECK(24+base+stride*count+off+6*n<=duel_block_length(title->loaded[0]));
    return (PcCellParts){p+base+stride*count+off,n};
}
/* EUR */
static FILE *out;
static int frames;
static void write_state(int full){
    Title *t=&gOv018_Title;
    int state[]={t->phase,t->phaseTimer,t->phaseLength,t->blinkTimer,t->phaseDone,
        t->choice,t->onlyNewGame,gSharedState.result,events,reads,clears,callback!=NULL};
    CHECK(fwrite(state,sizeof state,1,out)==1 && fwrite(t->scroll,sizeof t->scroll,1,out)==1);
    CHECK(fwrite(host_io,sizeof host_io,1,out)==1 && fwrite(host_oam,sizeof host_oam,1,out)==1);
    CHECK(fwrite(host_palette,sizeof host_palette,1,out)==1);
    if(full)CHECK(fwrite(host_vram,0xa4000,1,out)==1);
}
int main(int argc,char **argv){
    CHECK(argc==4 && card_open_eur(argv[1]));
    out=fopen(argv[3],"wb");
    CHECK(out);
    int pc=atoi(argv[2]);
    for(int lang=0;lang<6;lang++)for(int route=0;route<5;route++){
        int live=duel_live_bytes(0);
        present=route!=0;
        events=reads=clears=0;
        music=1;
        gSharedState.version=2;
        gSave.language=lang;
        memset(host_io,0,sizeof host_io);
        memset(host_vram,0x55,0xa4000);
        CHECK((pc?Ov018_InitTitle:eur_Init)()==1 && callback==Ov018_VBlank);
        CHECK(gOv018_Title.onlyNewGame==!present && gOv018_Title.gameText.language==lang);
        void *block=scene_allocate(&gOv018_Allocator,32);
        CHECK(block);
        scene_release(&gOv018_Allocator,block);
        write_state(1);
        CHECK(Ov018_LoadTitleBackgrounds());
        for(int i=1;i<=30;i++)CHECK(Ov018_FadeInTitle()==(i==30));
        int done=0,back=0;
        for(int tick=0;tick<1500 && !done;tick++){
            Title *t=&gOv018_Title;
            int phase=t->phase;
            gKeys.pressed=gKeys.repeated=0;
            if(route&1 && phase==PHASE_WAIT) t->skip=1;
            if(phase==PHASE_MENU){
                if(route==4)music=-1;
                else if((route==2||route==3) && !back && t->choice==CHOICE_CONTINUE)gKeys.repeated=KEY_DOWN;
                else gKeys.pressed=KEY_A;
            }
            if(phase==PHASE_WARNING){
                if(route==3){gKeys.pressed=KEY_B;back=1;}
                else gKeys.pressed=KEY_START;
            }
            done=(pc?Ov018_RunTitle:eur_Run)();
            callback();
            write_state(phase!=t->phase && (t->phase==PHASE_WARNING || t->phase==PHASE_END));
            frames++;
        }
        CHECK(done && (pc?Ov018_FinishTitle:eur_Finish)() && !callback);
        CHECK(reads==(route==1 || route==3) && clears==(route==0 || route==2));
        if(!pc){SpriteList_Free(ENGINE_SUB);Text_FreeFonts();}
        CHECK(!gOv018_Title.animationBank && !gOv018_Title.bgFile && duel_live_bytes(0)==live);
        write_state(0);
    }
    CHECK(!fclose(out));
    printf("title %d frames, 30 lifetimes\n",frames);
}
