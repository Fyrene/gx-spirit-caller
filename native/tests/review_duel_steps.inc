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
extern unsigned char data_ov002_022d0f2c[], host_io[8192],data_ov002_022d1014[];
extern int data_ov002_022d1ae4[], data_ov002_022d1a9c[];
extern unsigned char data_ov002_022d0f7c[],data_ov002_022d0f98[];
extern PcFieldMenu data_ov002_022d1410;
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
#define func_ov002_022b52c4(p) record(1,p)
#define func_ov002_022b5590(p) record(2,p)
#define func_ov002_022bdb18(p) record(3,p)
#define pc_reset_board_effects() record(3,&data_ov002_022d28fc)
#define func_ov002_022b2fbc(p) record(4,p)
#define func_ov002_0229d09c(p,q,a,b) do{CHECK(a==gSharedState.unkbbc[1] && b==gSharedState.unkbbc[0]);record(5,p);record(6,q);}while(0)
#define func_ov002_022a37c4(p) record(7,p)
#define func_ov002_022a5d28(p) record(8,p)
#define func_ov002_022affe4(p) record(9,p)
#define func_ov002_022aacc0(p) record(10,p)
#define func_ov002_022ae7b4(p) record(11,p)
#define func_ov002_0229f57c(p) record(12,p)
#define func_ov002_0229a414(v) record(13+(v),NULL)
#define func_ov002_021ae89c() record(14,NULL)
#define func_ov002_021aea58() record(15,NULL)
#define func_0208e2f4(p,a,b) do{CHECK((a)==63 && (b)==-16);record(16,(const void *)(p));}while(0)
#define func_ov002_022aa7b8(p) record(17,p)
#define func_ov002_022a57b8(p,a,b) do{CHECK((a)==1 && !(b));record(18,p);}while(0)
#define func_ov002_02299d34() music
#define Sound_PlayMusic(id,a,b,c) do{CHECK((id)==music && (a)==1 && !(b) && (c)==-1);record(19,NULL);}while(0)
#define func_ov002_0229a7e8 pc_start
#define func_ov002_0229a98c pc_frame
/* 7e8 */
#define func_ov002_0229a49c() record(21,NULL)
#define Keys_Update() record(22,NULL)
#define Touch_Update() record(23,NULL)
#define func_ov002_0229d154(p) record(24,p)
#define func_ov002_022a5984(p) record(25,p)
#define pc_update_field(p,sound) record(25,p)
#define func_ov002_022a215c(p) record(26,p)
#define func_ov002_022b0198(p) record(27,p)
#define func_ov002_022a86ec(p) record(28,p)
#define func_ov002_022aed20(p) record(29,p)
#define func_ov002_022ab3e0(p) ((void)0)
#define func_ov002_022b394c(p) record(30,p)
#define func_ov002_022b53c4(p) record(33,p)
#define func_ov002_022b595c(p) record(34,p)
#define func_ov002_022bdb44(p) record(35,p)
#define pc_collect_effects(p) record(35,p)
#define ScriptPlayer_Update() record(36,NULL)
#define Object3d_Update() record(37,NULL)
#define func_ov002_021b0a30 done
#define func_ov002_022a8c90(p) do{record(38,p);record(39,NULL);}while(0)
#define func_ov002_022a85a4(p) record(38,p)
#define pc_draw_clock() record(39,NULL)
#define func_ov002_022a59ec(p) record(40,p)
#define pc_draw_field(p) record(40,p)
#define func_ov002_022a2f58(p) record(41,p)
#define func_ov002_022af304(p) record(42,p)
#define func_ov002_022a8ca8(p) record(43,p)
#define func_ov002_022b02d4(p) record(44,p)
#define func_ov002_022ab3e4(p) record(45,p)
#define func_ov002_022b50a4(p) record(46,p)
#define func_ov002_022b540c(p) record(47,p)
#define func_ov002_022b8098(p) ((void)0)
#define func_ov002_022bdb84(p) ((void)0)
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
    words=(int *)(void *)(data_ov002_022d0f2c+0xd0);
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
                memset(&data_ov002_022cd73c,0,sizeof(PcDuelSetup));
                memset(&data_ov002_022d1af8,0,sizeof(PcLifeHud));
                CHECK((pc?pc_start:eur_7e8)() && !words[0] && words[1]==(i<4?4:i) && words[2]==music);
                CHECK(!memcmp(&data_ov002_022cd73c,(char *)&gSharedState+0xc38,556) && !gSharedState.unk2c);
                CHECK(!memcmp(data_ov002_022d1af8.character,gSharedState.unkbbc,8));
                if(!pc)memcpy(ref,&logbook,sizeof ref);else CHECK(!memcmp(ref,&logbook,sizeof ref));
            }
            starts++;
        }
        if(k>=0)Task_InvokeLocked(expected);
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
