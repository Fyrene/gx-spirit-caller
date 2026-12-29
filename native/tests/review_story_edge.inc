#include "game/ov011_core.h"
#include "story_pending.h"
#include "display_regs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);} }while(0)
static int trace[40],used,mode,pass,when;
static Instruction code;
static Instruction *legacy;
static void mark(int value){ CHECK(used<40); trace[used++]=value; }
static void prepare(void){
    mark(2);
    Instruction *p=(mode&1)?&code:NULL;
    if(pass)pc_queue_story_code(p);
    else legacy=p;
}
static void start(void *p){
    CHECK(used==2 && p==((mode&1)?&code:NULL));
    mark(3);
}
static int field(int area,int spot,int time){
    CHECK(area==gOv011_Map.area && spot==gOv011_Map.spot && time==when);
    mark(4);
    return 17;
}
#define StoryEvent_PreviewScript(p) mark((p)==&gOv011_Script?1:-1)
#define Story_PrepareScript prepare
#define Ov000_StartScript start
#define SysWork_GetTime() when
#define Ov011_GetSpotField field
#define Ov000_IsWindowMoving() (mode&2)
#define Ov000_IsWindowOpen() (mode&4)
#define Ov011_UpdateAmbience(x) mark(10+(x))
#define Ov011_MeetPerson() mark(11)
#define Ov000_PauseScript(x) mark(20+(x))
#define Ov000_HideTimeBar(x) mark(30+(x))
#define Ov000_SetWindowStyle(x) mark(40+(x))
#define Ov011_ShowWindow() mark(50)
#define Ov000_LoadWindowFrame(x) mark(60+(x))
#define Ov000_SetNameColour(x) mark(70+(x))
#define Ov011_EndHighlight() mark(80)
#define Ov011_UpdateChoice() mark(90)
/* EUR */
/* PC */
int main(void){
    int trials=0;
    for(mode=0;mode<128;mode++)for(when=0;when<3;when++)for(int direct=0;direct<2;direct++){
        static MapWork expected;
        SystemWork state;
        int n=0, events[40];
        for(pass=0;pass<2;pass++){
            memset(&gOv011_Map,0,sizeof gOv011_Map);
            memset(SYSTEM_WORK(),0,sizeof state);
            gOv011_Map.area=mode%6;
            gOv011_Map.spot=mode%8;
            gOv011_Map.scriptStep=SCRIPT_STEP_RUN;
            gOv011_Map.scriptKind=(mode&8)?SCRIPT_STORY:SCRIPT_STORY+1;
            gOv011_Map.enterPlace=(mode>>4)&1;
            gOv011_Map.storyFollows=1;
            SYSTEM_WORK()->hideWindow=(mode>>5)&1;
            SYSTEM_WORK()->showWindow=(mode>>6)&1;
            used=0;
            if(direct)CHECK((pass?pc_run:eur_run)()==17 && used==4);
            else (pass?pc_update:eur_update)();
            CHECK(!pc_take_story_code());
            if(!pass){
                n=used;
                memcpy(events,trace,n*sizeof(int));
                memcpy(&expected,&gOv011_Map,sizeof expected);
                memcpy(&state,SYSTEM_WORK(),sizeof state);
            }else{
                CHECK(used==n && !memcmp(events,trace,n*sizeof(int)));
                CHECK(!memcmp(&expected,&gOv011_Map,sizeof expected));
                CHECK(!memcmp(&state,SYSTEM_WORK(),sizeof state));
            }
        }
        trials++;
    }
    printf("story %d map calls\n",trials);
}
