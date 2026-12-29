#include "game/ov012_core.h"
#include "story_pending.h"
#include "display_regs.h"
#include "card.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);} }while(0)
static unsigned char rows[7][4];
static int released,pressed,hit,sound;
static int read_hit(int x,int y){ CHECK(x==17 && y==59); return hit; }
#define Touch_IsReleased() released
#define Ov012_GetPressedButton() pressed
#define Touch_GetPoint(x,y) (*(x)=12,*(y)=60)
#define Ov012_GetObjectAt read_hit
#undef PLAY_SOUND
#define PLAY_SOUND(x) (sound=(x))
/* eur_ReadInput */
/* pc_ReadInput */
static int pass,route,mode,buttons,starts,trigger;
static Instruction code,*oldCode;
static char selected[36];
static void literal(char *out,const char *fmt,...){
    va_list ap;
    va_start(ap,fmt);
    int n=vsnprintf(out,36,fmt,ap);
    va_end(ap);
    CHECK(n>0 && n<36);
}
static void prepare(void){
    if(pass)pc_queue_story_code(&code);
    else oldCode=&code;
}
static void start(void *p){CHECK(p==&code);starts++;}
static void runFile(const char *p){CHECK(strlen(p)<sizeof selected);strcpy(selected,p);}
static void draw(Ov000Button *p){CHECK(p==gOv012_Room.buttons);buttons++;}
#define Ov012_DrawOutline() ((void)0)
#define Ov012_DrawMenuIcons() ((void)0)
#define Ov000_IsFadeOver() 1
#define Ov000_ShowFinger(x) ((void)0)
#define StoryEvent_ClearNextSceneAndPlace() ((void)0)
#define StoryEvent_SetTrigger(x) (trigger=(x))
#define Story_GetEventState() (mode&1)
#define StoryEvent_HasPendingEvent() (mode&2)
#define Story_PrepareScript prepare
#define Ov000_StartScript start
#define Ov000_IsMenuDone() 1
#define Ov000_GetMenuChoice() ((int)BED_SLEEP)
#define SysWork_CanSleep() (route!=3)
#define Ov000_RunScriptFile runFile
#define Ov000_IsScriptDone() 1
#define SysWork_GetNextScene() 0
#define Ov000_DrawButton draw
#define Ov000_UpdateStory() ((void)0)
#define SpriteList_Send(x) ((void)0)
#define SpriteList_Clear(x) ((void)0)
#define Ov000_UpdateScreens() ((void)0)
/* eur_UpdateRoom */
/* pc_UpdateRoom */
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    char path[36];
    CHECK(card_overlay_data(12,0x21cc108-0x21c9d60,rows+1,24));
    CHECK(!memcmp(rows+1,&gOv012_NextObjects,24));
    CHECK(card_overlay_data(12,0x21cc674-0x21c9d60,path,sizeof path));
    CHECK(memchr(path,0,sizeof path) && !strcmp(path,gOv012_PathNoSleepYet) && !strchr(path,'%'));
    int count=0;
    for(int obj=0;obj<=6;obj++)for(int keys=0;keys<32;keys++)
    for(released=0;released<2;released++)for(pressed=0;pressed<2;pressed++)for(hit=0;hit<=6;hit++){
        gKeys.pressed=((keys&1)?KEY_A:0)|((keys&2)?KEY_UP:0)|((keys&4)?KEY_DOWN:0)|
                      ((keys&8)?KEY_LEFT:0)|((keys&16)?KEY_RIGHT:0);
        Room expected;
        int effect=0;
        for(pass=0;pass<2;pass++){
            memset(&gOv012_Room,0,sizeof expected);
            gOv012_Room.object=obj;
            gOv012_Room.scrollX=5*4096;
            gOv012_Room.scrollY=-4096;
            sound=-1;
            (pass?pc_ReadInput:eur_ReadInput)();
            CHECK(gOv012_Room.object<=6);
            if(!pass){memcpy(&expected,&gOv012_Room,sizeof expected);effect=sound;}
            else CHECK(!memcmp(&expected,&gOv012_Room,sizeof expected) && sound==effect);
        }
        count++;
    }
    printf("room %d input pairs\n",count);
    count=0;
    for(route=0;route<4;route++)for(mode=1;mode<=3;mode++)for(int delay=0;delay<=60;delay++){
        Room expected;
        int effect=0;
        for(pass=0;pass<2;pass++){
            memset(&gOv012_Room,0,sizeof expected);
            gOv012_Room.step=route==0?STEP_START:route==1?STEP_SCRIPT:STEP_MENU;
            gOv012_Room.object=OBJECT_BED;
            gOv012_Room.mailSoundDelay=delay;
            gOv012_Room.newMail=1;
            buttons=starts=sound=trigger=0;
            selected[0]=0;
            CHECK((pass?pc_UpdateRoom:eur_UpdateRoom)()==0 && buttons==1);
            CHECK(!pc_take_story_code());
            if(route==3)CHECK(!starts && !strcmp(selected,path));
            else CHECK(starts==1 && !selected[0] && trigger==(route==2?8:4));
            if(!pass){memcpy(&expected,&gOv012_Room,sizeof expected);effect=sound;}
            else CHECK(!memcmp(&expected,&gOv012_Room,sizeof expected) && sound==effect);
        }
        count++;
    }
    printf("room %d story updates\n",count);
}
