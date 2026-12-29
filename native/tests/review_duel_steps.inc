#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "field_status.h"
#include "game/scene2d.h"
#include "duel_setup.h"
#include "duel_video.h"
#include "field_setup.h"
#include "card_focus.h"
#include "life_hud.h"
#include "resources.h"
#include "board_pool.h"
#include "records.h"
#include "card.h"
#include "geometry_buffer.h"
#define CHECK(x) do{if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);}}while(0)
extern unsigned char gOv002_DuelScene[], host_io[8192],gOv002_SmallCardCache[];
extern int gOv002_PhaseBar[], gOv002_ActionMenu[];
extern unsigned char gOv002_DuelSpriteOamManager[],gOv002_BoardOamManager[];
extern PcFieldMenu gOv002_BoardView;
extern void duel_tick_timer(void);
static int swap_word,gDepthBufferW,gManualSort,stop,ticks,music;
static int *words;
static struct {int n,frame[160],timer[160],ids[160];const void *ptr[160];} logbook;
static void record(int id,const void *p){
    int i=logbook.n++;
    CHECK(i<160);
    logbook.ids[i]=id;logbook.ptr[i]=p;logbook.timer[i]=words[1];logbook.frame[i]=gSharedState.frame;
}
static unsigned char *expected;
static size_t length;
static void observe_bytes(void *p,size_t n){
    CHECK(n && n==length && !memcmp(p,expected,n));record(20,NULL);
}
static int done(void){record(31,NULL);return ++ticks==stop;}
static int current(void){record(32,NULL);return music;}
#define Ov002_InitCardTextView(p) record(1,p)
#define Ov002_InitDuelEffects(p) record(2,p)
#define Ov002_InitSpriteEffects(p) record(3,p)
#define pc_reset_board_effects() record(3,&gOv002_SpriteEffects)
#define Ov002_InitDuelStatus(p) record(4,p)
#define Ov002_LoadSmallCardBack(p,q,a,b) do{CHECK(a==gSharedState.unkbbc[1] && b==gSharedState.unkbbc[0]);record(5,p);record(6,q);}while(0)
#define Ov002_InitDuelBanners(p) record(7,p)
#define Ov002_InitBoardView(p) record(8,p)
#define Ov002_InitPhaseBar(p) record(9,p)
#define Ov002_InitCardInfoGraphics(p) record(10,p)
#define Ov002_InitActionMenu(p) record(11,p)
#define Ov002_InitDialogGraphics(p) record(12,p)
#define Ov002_SetCardTextView(v) record(13+(v),NULL)
#define Ov002_InitDuel() record(14,NULL)
#define Ov002_InitKind1Duel() record(15,NULL)
#define G2x_SetPlaneBrightness(p,a,b) do{CHECK((a)==63 && (b)==-16);record(16,(const void *)(p));}while(0)
#define Ov002_LoadDuelField(p) record(17,p)
#define Ov002_StartDuelBannerMode(p,a,b) do{CHECK((a)==1 && !(b));record(18,p);}while(0)
#define Ov002_ChooseDuelMusic() music
#define Sound_PlayMusic(id,a,b,c) do{CHECK((id)==music && (a)==1 && !(b) && (c)==-1);record(19,NULL);}while(0)
#define Ov002_StartDuelScene pc_start
#define Ov002_RunDuelFrame pc_frame
/* 7e8 */
#define Ov002_UpdateDuelTimers() record(21,NULL)
#define Keys_Update() record(22,NULL)
#define Touch_Update() record(23,NULL)
#define Ov002_AgeSmallCardPictures(p) record(24,p)
#define Ov002_UpdateDuelBanner(p) record(25,p)
#define pc_update_field(p,sound) record(25,p)
#define Ov002_UpdateDialog(p) record(26,p)
#define Ov002_UpdatePhaseBar(p) record(27,p)
#define Ov002_UpdateBoard(p) record(28,p)
#define Ov002_UpdateActionMenu(p) record(29,p)
#define Ov002_UpdateCardInfoStub(p) ((void)0)
#define Ov002_UpdateDuelStatus(p) record(30,p)
#define Ov002_UpdateCardText(p) record(33,p)
#define Ov002_UpdateDuelEffects(p) record(34,p)
#define Ov002_UpdateSpriteEffects(p) record(35,p)
#define pc_collect_effects(p) record(35,p)
#define ScriptPlayer_Update() record(36,NULL)
#define Object3d_Update() record(37,NULL)
#define Ov002_RunDuelStep done
#define Ov002_DrawBoardTimersAndWaitIcon(p) do{record(38,p);record(39,NULL);}while(0)
#define Ov002_DrawOpponentWaitIcon(p) record(38,p)
#define pc_draw_clock() record(39,NULL)
#define Ov002_DrawDuelBanner(p) record(40,p)
#define pc_draw_field(p) record(40,p)
#define Ov002_DrawDialog(p) record(41,p)
#define Ov002_DrawActionMenu(p) record(42,p)
#define Ov002_DrawBoard(p) record(43,p)
#define Ov002_DrawPhaseBar(p) record(44,p)
#define Ov002_DrawCardInfo(p) record(45,p)
#define Ov002_DrawDuelStatus(p) record(46,p)
#define Ov002_DrawCardText(p) record(47,p)
#define Ov002_DrawDuelEffectsStub(p) ((void)0)
#define Ov002_DrawSpriteEffectsStub(p) ((void)0)
#define ScriptPlayer_Draw() record(48,NULL)
#define Object3d_Draw() record(49,NULL)
#define NNS_G2dApplyOamManagerToHW(p) record(50,p)
#define NNS_G2dResetOamManagerBuffer(p) record(51,p)
#define Sound_GetCurrentMusic current
/* 98c */
static void reset(int i){
    memset(&logbook,0,sizeof logbook);
    words[0]=77;words[1]=i;words[2]=-1;
    gSharedState.frame=100;gSharedState.unk2c=9;
    ticks=0;
}
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    _Static_assert(offsetof(SharedState,random)==0xc38 && sizeof(PcDuelSetup)==0x22c &&
        offsetof(SharedState,frame)==0x38 && offsetof(SharedState,extraFrames)==0x30,"scene fields");
    words=(int *)(void *)(gOv002_DuelScene+0xd0);
    int ids[]={/* IDS */},starts=0,frames=0;
    unsigned char ref[sizeof logbook];
    int live=duel_live_bytes(0);
    for(int k=-3;k<45;k++){
        gSharedState.duelType=k<0?k+3:3;
        if(k>=0){
            gSharedState.puzzle=ids[k];
            expected=File_Load(Puzzle_GetFile(ids[k]),4,0);length=duel_block_length(expected);
        }
        for(int i=0;i<8;i++){
            music=39+i;
            gSharedState.unkbbc[0]=i;gSharedState.unkbbc[1]=10-i;
            for(int j=0;j<556;j++)((unsigned char *)&gSharedState)[0xc38+j]=(u8)(i+j);
            for(int pc=0;pc<2;pc++){
                reset(i);
                memset(&gOv002_DuelInfo,0,sizeof(PcDuelSetup));
                memset(&gOv002_DuelStatus,0,sizeof(PcLifeHud));
                CHECK((pc?pc_start:eur_7e8)() && !words[0] && words[1]==(i<4?4:i) && words[2]==music);
                CHECK(!memcmp(&gOv002_DuelInfo,(char *)&gSharedState+0xc38,556) && !gSharedState.unk2c);
                CHECK(!memcmp(gOv002_DuelStatus.character,gSharedState.unkbbc,8));
                if(!pc)memcpy(ref,&logbook,sizeof ref);else CHECK(!memcmp(ref,&logbook,sizeof ref));
            }
            starts++;
        }
        if(k>=0)Memory_FreeBlock(expected);
        CHECK(duel_live_bytes(0)==live);
    }
    pc_geometry_begin();
    for(int limit=0;limit<10;limit++)for(stop=0;stop<7;stop++)for(int i=0;i<9;i++)
    for(int m=0;m<4;m++)for(music=39;music<45;music++){
        gManualSort=m&1;gDepthBufferW=m>>1;gSharedState.extraFrames=limit;
        reset(i);
        int result=eur_98c(),timer=words[1],frame=gSharedState.frame;
        memcpy(ref,&logbook,sizeof ref);
        reset(i);
        CHECK(pc_frame()==result && words[1]==timer && gSharedState.frame==frame);
        const PcGeometryFrame *front=pc_geometry_front();
        CHECK(front && swap_word==(front->manual_sort|(front->w_buffer<<1)));
        CHECK(!memcmp(ref,&logbook,sizeof ref));frames++;
    }
    pc_geometry_release();
    printf("%d starts, %d frame schedules\n",starts,frames);
}
