#include "game/ov013_core.h"
#include "card.h"
#include "resources.h"
static DuelCardTables eur_cards;
static PcPackTables eur_packs;
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"academy %d %s\n",__LINE__,#x);exit(1);} }while(0)
static int mask, calls, choiceSize, count, day, seq[16], pos;
static GraphicsLoadRequest loads[2];
static void menu(unsigned size,char *heading,char *choices,unsigned back){
    CHECK(heading==GameText_Get(TEXT_WHERE_WILL_YOU_GO) && back==1);
    CHECK(choices==gOv013_MenuText && size<=2);
    calls++;
    choiceSize=size;
}
static void *loadFile(const char *path,int align,int flags){
    CHECK(count<2 && align==4 && !flags && pos==1+count*3);
    CHECK(!strcmp(path,count?"BustupBG/b_bg101.LZ5bg":"Academia/Academy_Sita.LZ5bg"));
    pos++;
    return (void *)path;
}
static void submit(GraphicsLoadRequest *b){
    CHECK(count<2 && pos==2+3*count && b->file==gOv013_AcademyFiles.backgrounds[count]);
    CHECK(b->layer==(count?LAYER_DB_BG1:LAYER_BG1) && b->tileOffset==(count?0x2000:0));
    CHECK(b->width==32 && b->height==32 && b->extendedSlot==3 && b->useExtendedPalette);
    memcpy(&loads[count],b,sizeof *b);
    pos++;
}
static void release(void *file){
    CHECK(pos==3+3*count && file==loads[count].file);
    count++;
    pos++;
}
static int part(void){ CHECK(!pos++); return day; }
#define SysWork_GetPartOfDay part
#define File_Load loadFile
#define GraphicsLoad_Run submit
#define Memory_Free release
#define Academy_GetOpenPlaces() mask
#define Ov000_FillInNames(x) (x)
#define Ov000_OpenMenu menu
#define VBlank_ClearCallback() seq[pos++]=1
#define pc_release_story_script() seq[pos++]=8
#define Ov000_FreeBlockList() seq[pos++]=2
#define Ov013_FreeOptionalWorkBlock() seq[pos++]=3
#define Ov000_SetCursorSounds(x) seq[pos++]=4+(x)
#define GameText_Free() seq[pos++]=5
#define SpriteList_Free(x) seq[pos++]=6+(x)
#define Ov013_LoadBackgrounds pc_bg
#define Ov013_OpenPlaceMenu pc_menu
#define Ov013_FreeAcademy pc_free
#include "pc/academy/Ov013_LoadBackgrounds.c"
#include "pc/academy/Ov013_OpenPlaceMenu.c"
#include "pc/academy/Ov013_FreeAcademy.c"
/* EUR */
#undef GameText_Free
#undef pc_release_story_script
#include "story_pending.h"
static int passNumber, buttons, arrivals, launches, maskMode;
static Instruction script;
static Instruction *oldCode;
static void prepare(void){
    if(passNumber)pc_queue_story_code(&script);
    else oldCode=&script;
}
static void start(void *p){ CHECK(p==&script); arrivals++; }
static void pathForPack(int id,char *path){ CHECK(id==7); strcpy(path,"pack"); }
static void launch(char *path){ CHECK(!strcmp(path,"pack")); launches++; }
static void button(Ov000Button *p){ CHECK(p==gOv013_Work.tasks); buttons++; }
#define Ov013_ScrollBackgrounds() ((void)0)
#define Ov000_DrawButton button
#define Ov000_UpdateStory() ((void)0)
#define SpriteList_Send(x) ((void)0)
#define SpriteList_Clear(x) ((void)0)
#define Ov000_UpdateScreens() ((void)0)
#define Ov000_RemoveBlendPlanes(a,b,c) ((void)0)
#define StoryEvent_SetTrigger(x) ((void)0)
#define SysWork_SetPlace(x) ((void)0)
#define Ov000_ShowFinger(x) ((void)0)
#define Story_GetEventState() (maskMode&1)
#define StoryEvent_HasPendingEvent() (maskMode&2)
#define Ov000_SetScriptMenuBack(x) ((void)0)
#define Story_PrepareScript prepare
#define Ov000_StartScript start
#define Ov000_ShowWindow() ((void)0)
#define Store_GetScriptPath pathForPack
#define Ov000_RunScriptFile launch
#define Ov013_UpdateAcademy pc_update
#include "pc/academy/Ov013_UpdateAcademy.c"
/* UPDATE */
static void updates(void){
    int trials=0;
    for(maskMode=0;maskMode<4;maskMode++) for(int bit=0;bit<(maskMode?8:26);bit++)
    for(int pattern=0;pattern<4;pattern++){
        AcademyWork expected;
        SystemWork state;
        for(passNumber=0;passNumber<2;passNumber++){
            memset(&gOv013_Work,0,sizeof expected);
            memset(SYSTEM_WORK(),0,sizeof state);
            memset(SCRIPT_WORK(),pattern*85,32);
            SCRIPT_WORK()->scriptRef=0;
            gOv013_Work.step=maskMode?STEP_ARRIVE:STEP_START_AFTERWARDS;
            gOv013_Work.place=maskMode?bit:PLACE_STORE;
            gOv013_Work.scripts=SCRIPT_PRE_LIST;
            gOv013_Work.script=pattern;
            unsigned more=(pattern&1 && bit<25)?1u<<25:0;
            SYSTEM_WORK()->preLists=(1u<<bit)|more;
            arrivals=launches=buttons=0;
            CHECK((passNumber?pc_update:eur_update)()==0 && buttons==1);
            CHECK(!pc_take_story_code());
            if(maskMode)CHECK(arrivals==1 && gOv013_Work.storyShown && gOv013_Work.step==STEP_STORY);
            else{
                CHECK(launches==1 && SYSTEM_WORK()->preLists==more);
                CHECK(((unsigned char *)SCRIPT_WORK())[26]==bit+1);
                CHECK(gOv013_Work.scripts==(more?SCRIPT_PRE_LIST:0));
            }
            if(!passNumber){
                memcpy(&expected,&gOv013_Work,sizeof expected);
                memcpy(&state,SYSTEM_WORK(),sizeof state);
            }else{
                CHECK(!memcmp(&expected,&gOv013_Work,sizeof expected));
                CHECK(!memcmp(&state,SYSTEM_WORK(),sizeof state));
            }
        }
        trials++;
    }
    printf("academy %d arrivals and pack updates\n",trials);
}
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    updates();
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    int trials=0, longest=0;
    int live=duel_live_bytes(0);
    for(int lang=0;lang<6;lang++){
        Script expected;
        Portrait portraits[PORTRAITS];
        gSave.language=lang;
        for(int pass=0;pass<2;pass++){
            memset(&gOv000_Script,0x36,sizeof expected);
            memset(gOv000_Portraits,0,sizeof portraits);
            (pass?Ov000_InitScripts:eur_init_scripts)();
            CHECK(gOv000_Script.state.isDone && gOv000_ScriptTexts.offsets && gOv000_ScriptTexts.texts);
            if(!pass){
                memcpy(&expected,&gOv000_Script,sizeof expected);
                memcpy(portraits,gOv000_Portraits,sizeof portraits);
            }else{
                CHECK(!memcmp(&expected,&gOv000_Script,sizeof expected));
                CHECK(!memcmp(portraits,gOv000_Portraits,sizeof portraits));
            }
            gOv000_Script.state.code=Memory_AllocForGroup(32,4,0);
            gOv000_Script.state.text=Memory_AllocForGroup(64,4,0);
            pc_release_story_script();
            CHECK(!gOv000_Script.state.text && !gOv000_Script.state.code);
            CHECK(!gOv000_ScriptTexts.offsets && !gOv000_ScriptTexts.texts);
            CHECK(duel_live_bytes(0)==live);
        }
    }
    puts("six script initialization and release pairs OK");
    for(int lang=0;lang<6;lang++){
        gSave.language=lang;
        GameText_Load(lang);
        for(mask=0;mask<256;mask++) for(int page=0;page<=2;page++){
            int n=__builtin_popcount((unsigned)mask>>(3*page));
            if(n>4)n=4;
            if(page && n<4)n++;
            if(n<2)continue;
            size_t bound=0;
            int bits=mask>>(3*page), entries=0;
            for(int i=3*page;bits && entries<4;i++,bits>>=1)if(bits&1){
                int msg=entries==3 && bits>1?TEXT_ANOTHER_PLACE:TEXT_PLACES+i;
                bound+=strlen(GameText_Get(msg))+strlen(gOv013_LineBreak);
                entries++;
            }
            if(page && entries<4)bound+=strlen(GameText_Get(TEXT_ANOTHER_PLACE))+strlen(gOv013_LineBreak);
            CHECK(bound<sizeof gOv013_MenuText);
            if((int)bound>longest)longest=(int)bound;
            AcademyWork before;
            for(int pass=0;pass<2;pass++){
                memset(&gOv013_Work,0x55,sizeof before);
                calls=0;
                (pass?pc_menu:eur_OpenPlaceMenu)(page);
                CHECK(calls==1 && choiceSize==n-2 && strlen(gOv013_MenuText)==bound);
                if(!pass)memcpy(&before,&gOv013_Work,sizeof before);
                else CHECK(!memcmp(&before,&gOv013_Work,sizeof before));
            }
            trials++;
        }
        GameText_Free();
    }
    for(day=0;day<3;day++){
        GraphicsLoadRequest expected[2];
        for(int pass=0;pass<2;pass++){
            pos=count=0;
            (pass?pc_bg:eur_LoadBackgrounds)(0);
            CHECK(pos==7 && count==2);
            if(!pass)memcpy(expected,loads,sizeof loads);
            else CHECK(!memcmp(expected,loads,sizeof loads));
        }
    }
    int order[7];
    pos=0;
    eur_FreeAcademy();
    CHECK(pos==7);
    memcpy(order,seq,sizeof order);
    pos=0;
    pc_free();
    CHECK(pos==8 && seq[0]==order[0] && seq[1]==8 && !memcmp(seq+2,order+1,6*sizeof(int)));
    printf("academy %d menus max %d bytes, three background pairs, teardown order OK\n",trials,longest);
}
