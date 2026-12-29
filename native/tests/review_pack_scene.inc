#include "pc/cell_player.c"
#include "game/ov008_core.h"
#include "card.h"
#include "script_data.h"
#include "resources.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);} }while(0)
extern void *Script_GetSharedHandle(int);
extern int CellAnimation_GetFrame(CellAnimation *);
static int header[2], resets;
static int logData[128], used, more;
static void entry(int a,int b,int c,int d,int e,int f,int g,int h){
    int args[]={a,b,c,d,e,f,g,h};
    CHECK(used<=120);
    memcpy(logData+used,args,sizeof args);
    used+=8;
}
#define Ov008_AddSprites entry
#define Ov008_DrawPoints(a,b,c,d) entry(a,b,c,d,-1,-1,-1,-1)
#define Ov008_HasMorePackText() more
#define Ov008_DrawFrame observed_draw
#include "pc/shop/Ov008_DrawFrame.c"
/* The EUR reset is immediately followed by two successful selections of
 * frame zero. No callbacks are attached to the shop cart. */
static void stopped(CellAnimation *p){ CHECK(!p->control.active); NNS_G2dResetAnimCtrlState(&((SceneCell *)p)->player->ctrl); resets++; }
#define NNS_G2dResetAnimCtrlState stopped
#define NNS_G2dSetAnimCtrlCurrentFrame CellAnimation_SetFrame
#define G2d_ApplyCellFrame CellAnimation_SetFrame
/* EUR */
static void openings(void){
    int raw[2];
    CHECK(card_main_data(0x020f87d8,raw,sizeof raw) && !(raw[0]&1) && raw[1]);
    ScriptPlayer_Init();
    ScriptPlayer_SetOption(0,1);
    ScriptPlayer_SetObjectLimit(OBJECT_3D,8);
    Object3d_Init(8);
    PcScriptSlot *bg=Script_Open(duel_script_header(PC_SHOP_BACKGROUND));
    CHECK(bg && Script_Start(bg));
    for(int trial=0;trial<64;trial++){
        int count=0;
        for(int pass=0;pass<2;pass++){
            memcpy(header,raw,sizeof raw);
            gScriptPlayer.state=trial%2+1;
            for(int i=1;i<=6;i++)Script_SetPath(i,NULL);
            (pass?Ov008_StartOpeningScript:eur_open)();
            PcScriptSlot *s=gOv008_Info.opening;
            CHECK(s && s->script==duel_script_header(PC_SHOP_OPENING) && !s->flag0);
            CHECK(!memcmp(header,raw,sizeof raw) && gScriptPlayer.state==1 && gScriptPlayer.users==2);
            if(!pass)count=s->count;
            CHECK(s->count==count && count>0);
            void *object=Script_FindObject(s,OBJECT_3D,0);
            CHECK(object && ScriptObject_GetValue(object,VALUE_PICTURE)==1);
            for(int i=1;i<=6;i++)CHECK(Script_GetSharedHandle(i)==gOv008_PathNoCard);
            CHECK(Script_Close(s));
            gOv008_Info.opening=NULL;
        }
    }
    CHECK(Script_Close(bg));
    ScriptPlayer_Finish();
    Object3d_Finish();
    puts("64 shop opening pairs");
}
static void frames(void){
    SpriteSet sets[2]={0};
    SpriteFiles paths={.nanr=gOv008_ButtonFiles.nanr,.ncer=gOv008_ButtonFiles.ncer};
    for(int k=0;k<2;k++){
        SpriteSet *s=&sets[k];
        pc_load_cell_set(&s->animations,&s->cells,s->sprites,12,0,0,ENGINE_SUB,&paths,0,0,s->loaded);
    }
    int trials=0,timer=1;
    for(int step=0;step<=STEP_LEAVE;step++)for(int keys=0;keys<2048;keys++){
        int expected[128],n=0,next=0;
        unsigned buttons=0;
        u16 colors[4];
        more=keys%2;
        gSharedState.frame=keys;
        for(int pass=0;pass<2;pass++){
            gOv008_Shop.step=step;
            gOv008_Shop.buttonsDown=keys;
            gOv008_Shop.cartTimer=timer;
            gOv008_Shop.spriteSets[0]=sets[pass];
            used=0;
            (pass?observed_draw:eur_draw)();
            if(!pass){
                n=used;
                next=gOv008_Shop.cartTimer;
                buttons=gOv008_Shop.buttonsDown;
                memcpy(expected,logData,n*sizeof(int));
                memcpy(colors,DB_OBJ_PALETTE(0)+7,sizeof colors);
            }else{
                CHECK(next==gOv008_Shop.cartTimer && buttons==gOv008_Shop.buttonsDown);
                CHECK(used==n && !memcmp(expected,logData,n*sizeof(int)));
                CHECK(!memcmp(colors,DB_OBJ_PALETTE(0)+7,sizeof colors));
                CellAnimation *a=sets[0].sprites[ANIMATION_CART],*b=sets[1].sprites[ANIMATION_CART];
                CHECK(a->cell==b->cell && CellAnimation_GetFrame(a)==CellAnimation_GetFrame(b));
                CHECK(a->control.time==b->control.time && a->control.active==b->control.active);
                CHECK(a->control.backwards==b->control.backwards);
            }
        }
        timer=next?next:(keys%3==0);
        trials++;
    }
    for(int k=0;k<2;k++)SpriteSet_Free(sets[k].animations,sets[k].sprites,sets[k].loaded);
    CHECK(resets>0);
    printf("shop %d frame pairs, %d resets\n",trials,resets);
}
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]) && duel_script_data_load("pc-scripts.bin"));
    frames();
    openings();
}
