#include <nitro/mi.h>
#include <nitro/std.h>
#include <nitro/os_format.h>
#include "game/ov000_story.h"
#include "display_regs.h"
#include "card.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdarg.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);} }while(0)
static int tx,ty,flags;
#define Touch_GetPoint(x,y) (*(x)=tx,*(y)=ty)
#define Touch_IsPressed() (flags&1)
#define Touch_IsHeld() (flags&2)
#define Touch_IsReleased() (flags&4)
#define Ov000_UpdateButton observed_button
#include "pc/Ov000_UpdateButton.c"
/* UpdateButton */
static void buttons(void){
    int trials=0;
    for(int shape=0;shape<4;shape++)for(flags=0;flags<8;flags++)
    for(int state=0;state<8;state++)for(tx=-1;tx<=256;tx++)for(ty=-1;ty<=192;ty++){
        Ov000Button a={.active=state&1,.held=(state>>1)&1,.cleared=state>>2,
            .penOn=1,.state=1,.x=shape==3?511:20,.y=30,
            .width=shape>=2?255:37,.height=shape==0?0:shape==1?11:255};
        Ov000Button b;
        memcpy(&b,&a,sizeof b);
        eur_UpdateButton(&a);
        observed_button(&b);
        CHECK(!memcmp(&a,&b,sizeof a));
        trials++;
    }
    printf("button %d inputs\n",trials);
}
/* DrawMenu */
static void menus(void){
    MenuLayout layout[3];
    CHECK(card_overlay_data(0,0x21b56b4-0x21aa4a0,layout,sizeof layout));
    CHECK(!memcmp(layout,gOv000_MenuLayouts,sizeof layout));
    REG_BG2CNT=7<<8;
    unsigned char *tiles=Layer_GetTiles(LAYER_BG2), *map=Layer_GetMap(LAYER_BG2);
    CHECK(tiles && map==tiles+0x3800);
    static unsigned char expected[0x4000];
    StoryWindow saved;
    int trials=0;
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    Text_LoadFonts(0xc0);
    for(int lang=0;lang<6;lang++){
        gSave.language=lang;
        GameText_Load(lang);
        for(int size=0;size<=2;size++)for(int base=0;base<2;base++)
        for(int options=0;options<4;options++)for(int first=0;first<8;first++){
            char lines[168]={0};
            for(int j=0;j<size+2;j++){
                char *s=GameText_Get(0x70c+(first+j)%8);
                CHECK(strlen(s)<64 && strlen(lines)+strlen(s)+2<=sizeof lines);
                strcat(lines,s);
                strcat(lines,"\n");
            }
            unsigned display=0;
            for(int pass=0;pass<2;pass++){
                StoryWindow *w=&gOv000_Story.window;
                memset(w,0,sizeof *w);
                w->size=size;
                w->menuTiles=base?0x120:0;
                REG_DISPCNT=0x10000;
                gOv000_Screens.states[0].planes=1;
                memset(tiles,0x63,sizeof expected);
                (pass?Ov000_DrawMenu:eur_DrawMenu)(options&1?GameText_Get(0x70a):NULL,options&2?lines:NULL);
                w->choiceState.rest=NULL;
                CHECK(gOv000_Screens.states[0].planes==(1|PLANE_BG2));
                if(!pass){
                    memcpy(expected,tiles,sizeof expected);
                    memcpy(&saved,w,sizeof saved);
                    display=REG_DISPCNT;
                }else{
                    CHECK(!memcmp(expected,tiles,sizeof expected) && REG_DISPCNT==display);
                    CHECK(!memcmp(&saved,w,sizeof saved));
                }
            }
            trials++;
        }
        GameText_Free();
    }
    Text_FreeFonts();
    printf("menu %d paired draws\n",trials);
}
static void literal(char *out,const char *fmt,...){
    va_list ap;
    va_start(ap,fmt);
    int n=vsnprintf(out,32,fmt,ap);
    va_end(ap);
    CHECK(n>0 && n<32);
}
/* WriteBackgroundFilePath */
static void paths(void){
    char black[sizeof "bg2d/blackBG.LZ5bg"];
    CHECK(card_overlay_data(0,0x21b68d0-0x21aa4a0,black,sizeof black));
    CHECK(!memcmp(black,gOv000_BlackBackground,sizeof black) && !strchr(black,'%'));
    int trials=0;
    for(int v=0;v<=4;v++)for(int pic=0;pic<=255;pic++)for(int day=0;day<=4;day++)
    for(int effect=0;effect<=6;effect++)for(int kind=0;kind<=1;kind++){
        int variant=v==4?255:v;
        if(kind && (variant!=255 || pic==15 || effect))continue;
        char a[64],b[64];
        memset(a,0x61,sizeof a);
        memset(b,0x61,sizeof b);
        eur_WriteBackgroundFilePath(variant,pic,day,effect,a,kind);
        Ov000_WriteBackgroundFilePath(variant,pic,day,effect,b,kind);
        CHECK(!memcmp(a,b,sizeof a) && strlen(a)<32);
        trials++;
    }
    printf("background %d paired paths\n",trials);
}
int main(int argc,char **argv){
    setbuf(stdout,NULL);
    CHECK(argc==2 && card_open_eur(argv[1]));
    buttons();
    menus();
    paths();
}
