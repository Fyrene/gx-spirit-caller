#include "game/ov009_core.h"
#include "card.h"
#include "script_data.h"
extern DuelCardTables *gCardData;
#define CardData_SetWork pc_bind_card_tables
#include "sprite_list.h"
#include "story_scene.h"
#include "geometry_buffer.h"
#include "janken/entry.h"
#include "effect_audio.h"
#include <nitro/gx.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"password %d %s\n",__LINE__,#x);exit(1);} }while(0)
extern int Ov009_InitPassword(void), Ov009_FinishPassword(void);
extern unsigned Card_GetId(int);
#define Ov009_LayOutDialog pc_layout
#include "pc/password/Ov009_LayOutDialog.c"
static int seq[32], pos, popped;
static void record(int k){ CHECK(pos<32); seq[pos++]=k; }
static void overlay(int n,int next,SceneStep step){
    CHECK(n==21 && next==-1 && step==Ov021_RunCreditsScene);
    record(21);
}
static int launch(void){ record(21); return 1; }
static int previous(void){ record(19); return popped; }
static void bright(u16 *reg,int b){
    CHECK(b==-16 && (reg==REG_MASTER_BRIGHT || reg==REG_DB_MASTER_BRIGHT));
    record(reg==REG_MASTER_BRIGHT?9:10);
}
extern void Object3d_Finish(void);
/* INIT */
#define Overlay_Request overlay
#define Scene_ReturnToPrevious previous
#define pc_start_credits launch
#define Ov009_EndKeypad(p) record((p)==&gOv009_Keypad?1:-1)
#define Ov009_EndDisplay(p) record((p)==&gOv009_Display?2:-2)
#define ScriptPlayer_Finish() record(3)
#define Object3d_Finish() record(4)
#define GameText_Free() record(5)
#define CardData_Free() record(6)
#define Text_FreeFonts() record(7)
#define Memory_FreeGroups() record(8)
#define pc_release_sprite_lists() record(11)
#define pc_geometry_release() record(12)
#define GXx_SetMasterBrightness_ bright
#include <stdarg.h>
#undef OS_SPrintf
static int OS_SPrintf(char *out,const char *format,...){
    va_list ap;
    va_start(ap,format);
    int n=vsnprintf(out,256,format,ap);
    va_end(ap);
    CHECK(n>=0 && n<256);
    return n;
}
/* EUR */
/* PC */
#undef pc_geometry_release
#undef Text_FreeFonts

#undef GXx_SetMasterBrightness_
static void endings(void){
    for(int credit=0;credit<2;credit++) for(popped=0;popped<2;popped++){
        gSharedState.creditsByPassword=credit;
        gOv009_Password.step=2;
        pos=0;
        int ref=eur_finish(), expected[11];
        CHECK(pos==11);
        memcpy(expected,seq,sizeof expected);
        pos=0;
        CHECK(observed_finish()==ref && pos==13 && seq[3]==11 && seq[11]==12);
        CHECK(!memcmp(seq,expected,3*sizeof(int)) && !memcmp(seq+4,expected+3,7*sizeof(int)));
        CHECK(seq[12]==expected[10]);
    }
}
static int cases;
static void dialog(int type,int key){
    static unsigned char io[8192], tiles[0x1c00], maps[2][0x800];
    Dialog expected;
    TextState text;
    for(int pass=0;pass<2;pass++){
        memset(&gTextState,0,sizeof gTextState);
        memset(&gOv009_Dialog,0xa5,sizeof(Dialog));
        REG_DB_DISPCNT=0x10000;
        char *base=Vram_GetBankBaseCD();
        void *a=G2S_GetBG0ScrPtr(), *b=G2S_GetBG1ScrPtr();
        memset(a,0x55,0x800);
        memset(b,0x33,0x800);
        memset(TEXT_TILES(base),0x92,sizeof tiles);
        CHECK((pass?pc_layout:eur_layout)(&gOv009_Dialog,type,key)==1);
        if(!pass){
            expected=gOv009_Dialog;
            text=gTextState;
            memcpy(io,host_io,sizeof host_io);
            memcpy(tiles,TEXT_TILES(base),sizeof tiles);
            memcpy(maps[0],a,0x800);
            memcpy(maps[1],b,0x800);
        }else{
            CHECK(!memcmp(&expected,&gOv009_Dialog,sizeof expected));
            CHECK(text.x==gTextState.x && text.y==gTextState.y);
            CHECK(!memcmp(io,host_io,sizeof host_io) && !memcmp(tiles,TEXT_TILES(base),sizeof tiles));
            CHECK(!memcmp(maps[0],a,0x800) && !memcmp(maps[1],b,0x800));
        }
    }
    cases++;
}
int main(int argc,char **argv){
    CHECK(argc==4 && card_open_eur(argv[1]) && duel_script_data_load("pc-scripts.bin"));
    int pass=atoi(argv[2]);
    FILE *snapshot=fopen(argv[3],"wb");
    CHECK(snapshot);
    endings();
    void *sdat=func_02006c0c("sound/sound_data.sdat",4,0);
    CHECK(sdat && pc_effect_attach(sdat,card_length(sdat)));
    void *sounds=func_02006c0c("sound/ds_data_hed.sdat",4,0);
    CHECK(sounds && pc_sound_open(sounds,card_length(sounds),pc_effect_driver()));
    for(int lang=0;lang<6;lang++){
        gSave.language=lang;
        CHECK(pc_password_resources());
        memset(host_io,0,sizeof host_io);
        memset(host_oam,0x33,sizeof host_oam);
        memset(host_palette,0x55,sizeof host_palette);
        memset(host_vram,0x77,0xa4000);
        pc_geometry_begin();
        gSharedState.creditsByPassword=lang%2;
        CHECK((pass?Ov009_InitPassword:eur_init)());
        CHECK(!gSharedState.creditsByPassword);
        CHECK(fwrite(host_io,sizeof host_io,1,snapshot)==1);
        CHECK(fwrite(host_oam,sizeof host_oam,1,snapshot)==1);
        CHECK(fwrite(host_palette,sizeof host_palette,1,snapshot)==1);
        CHECK(fwrite(host_vram,0xa4000,1,snapshot)==1);
        if(!pass)pc_keep_sprite_lists();
        CHECK(gCardData==&gOv009_GameText);
        int literal[]={TEXT_YES,TEXT_NO,TEXT_OK,TEXT_PASSWORDS+TEXT_CHECKING,TEXT_PASSWORDS+TEXT_NOT_AVAILABLE};
        for(int i=0;i<5;i++){
            char *s=GameText_Get(literal[i]);
            CHECK(s && strlen(s)<256 && !strchr(s,'%'));
        }
        dialog(DIALOG_NO_BUTTON,TEXT_CHECKING);
        dialog(DIALOG_OK,TEXT_NOT_AVAILABLE);
        for(int p=0;p<=65535;p+=257){
            gOv009_Keypad.price=p;
            dialog(DIALOG_YES_NO,TEXT_PRICE);
            dialog(DIALOG_OK,TEXT_TOO_EXPENSIVE);
        }
        for(int i=1;i<1460;i++){
            gOv009_Display.card=Card_GetId(i);
            if(!gOv009_Display.card)continue;
            char check[256];
            int len=snprintf(check,sizeof check,GameText_Get(TEXT_PASSWORDS+TEXT_ACQUIRED),Card_GetName(gOv009_Display.card));
            CHECK(len>=0 && len<256);
            dialog(DIALOG_OK,TEXT_ACQUIRED);
        }
        gOv009_Password.step=2;
        gSharedState.creditsByPassword=1;
        CHECK(!Ov009_FinishPassword() && pc_current_scene()==Ov021_RunCreditsScene);
        pc_geometry_release();
    }
    printf("password %d dialogs, four exit combinations, six credit launches\n",cases);
    CHECK(!fclose(snapshot));
    pc_sound_close();
    pc_effect_detach();
}
