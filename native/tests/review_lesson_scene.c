#include "game/ov010_core.h"
#include "academy/lessons/view.h"
#include "card.h"
#include "resources.h"
#include "effect_audio.h"
#include "controls.h"
#include <stdio.h>
#include <stddef.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d mode %d language %d %s\n",__LINE__,mode,lang,#x);return 1;} } while(0)
extern void *gSpriteQueues[2];
static int movements[3];
_Static_assert(offsetof(DuelCardTables,language)==0 && sizeof(((DuelCardTables *)0)->language)==4,
               "first word of card work");
extern DuelCardTables *gCardData;
static int lesson(int mode,int lang){
    gSave=(Save){.language=lang,.chapter=3,.part=1,.level=mode==MODE_PUZZLES?29:4};
    Text_SetLanguage(lang);
    pc_sample_controls(0,0,0,0);
    CHECK(Ov010_StartScene(mode)==1);
    CHECK(gOv010_Scene.mode==mode && gOv010_Scene.gameText.language==lang);
    CHECK(gCardData && gCardData->language==lang);
    CHECK((gCardData==&gOv010_Scene.gameText)==(mode==MODE_TUTORIAL));
    CHECK(!gOv015_ScrollBar.page && !gOv015_ScrollBar.max);
    CHECK(Ov010_LoadGraphics()==1 && gOv010_Scene.fade==20*4096);
    CHECK(*REG_MASTER_BRIGHT==0x8010 && *REG_DB_MASTER_BRIGHT==0x8010);
    for(int i=1;i<=20;i++){
        CHECK(Ov010_FadeIn()==(i==20));
        int dim=(20-i)*16/20;
        CHECK(*REG_MASTER_BRIGHT==(dim?0x8000+dim:0));
        CHECK(*REG_DB_MASTER_BRIGHT==*REG_MASTER_BRIGHT);
    }
    PcLessonView (*view)(void)=mode==MODE_TUTORIAL?pc_tutorial_view:pc_puzzle_view;
    int start=view().row;
    for(int t=0;t<126;t++){
        pc_sample_controls(t==2?KEY_DOWN:t==13?KEY_UP:0,0,0,0);
        CHECK(!Ov010_UpdateScene());
        if(t==11 && view().row!=start) movements[mode]++;
    }
    CHECK(view().row==start);
    int left=0;
    for(int t=0;t<50 && !left;t++){
        pc_sample_controls(t==0?KEY_B:0,0,0,0);
        left=Ov010_UpdateScene();
    }
    CHECK(left==1 && gOv010_Scene.fade==20*4096);
    pc_sample_controls(0,0,0,0);
    for(int i=1;i<=20;i++){
        unsigned prior=REG_DISPCNT;
        CHECK(Ov010_FadeOut()==(i==20));
        unsigned dim=16-(20-i)*16/20;
        CHECK(*REG_MASTER_BRIGHT==(0x8000|dim) && *REG_DB_MASTER_BRIGHT==*REG_MASTER_BRIGHT);
        CHECK(REG_DISPCNT==(i==20?(prior&~(unsigned)PLANES_MASK):prior));
    }
    CHECK(gSpriteQueues[0] && gSpriteQueues[1]);
    CHECK(Ov010_FinishScene()==1);
    CHECK(!gSpriteQueues[0] && !gSpriteQueues[1]);
    for(int i=0;i<3;i++) CHECK(!duel_live_bytes(i));
    return 0;
}
/* Select the omitted solved bit by the EUR file, not sequential puzzle IDs.
 * Groups 1,17,33 each have fifteen leaves. The fourth completion bit has
 * no matching heading and remains set after the original OR with -1. */
static int completion(void){
    int mode=MODE_PUZZLES,lang=1;
    unsigned *raw=func_02006c0c("DataRoom/puzzletree.bin",4,0);
    CHECK(raw && card_length(raw)==1384 && raw[1]==48 && raw[6]==3);
    int seen=0;
    for(int row=0;row<=48;row++){
        unsigned *leaf=raw+3+7*row;
        if(row && leaf[3]) continue;
        gSave=(Save){.language=lang,.chapter=3,.part=1,.level=29};
        Text_SetLanguage(lang);
        unsigned complete=15;
        for(int i=0;i<2;i++)
            gSave.puzzlesShown[i]=gSave.puzzlesPlayed[i]=gSave.puzzlesSolved[i]=~0u;
        if(row){
            unsigned id=leaf[4]&65535, parent=leaf[1];
            CHECK(id<64 && (parent==1 || parent==17 || parent==33));
            seen+=id==31;
            gSave.puzzlesSolved[id/32]&=~(1u<<(id%32));
            complete&=~(1u<<((parent-1)/16));
        }
        CHECK(Ov010_StartScene(mode) && Ov010_LoadGraphics());
        CHECK(Ov010_FinishScene() && gSave.puzzles.complete==complete);
        for(int i=0;i<3;i++) CHECK(!duel_live_bytes(i));
    }
    CHECK(seen==1);
    return 0;
}
int main(int argc,char **argv){
    int mode=0,lang=0;
    CHECK(argc==2 && card_open_eur(argv[1]));
    void *sdat=func_02006c0c("sound/sound_data.sdat",4,0);
    CHECK(sdat && pc_effect_attach(sdat,card_length(sdat)));
    void *sounds=func_02006c0c("sound/ds_data_hed.sdat",4,0);
    CHECK(sounds && pc_sound_open(sounds,card_length(sounds),pc_effect_driver()));
    const char *path[]={"/DataRoom/puzzletree.bin","/DataRoom/tutotree.bin"};
    for(int i=0;i<2;i++){
        unsigned address;
        char buf[40];
        CHECK(card_main_data(0x020c3f4c+8*i,&address,sizeof address));
        CHECK(card_main_data(address,buf,strlen(path[i])+1) && !strcmp(buf,path[i]));
    }
    for(lang=0;lang<6;lang++) for(mode=1;mode<=2;mode++) CHECK(!lesson(mode,lang));
    CHECK(movements[1]==6 && movements[2]==6 && !completion());
    printf("12 lesson cycles, 480 fade steps, %d/%d cursor round trips, 46 completion masks\n",
           movements[1],movements[2]);
    return 0;
}
