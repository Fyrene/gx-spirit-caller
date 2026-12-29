#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "records.h"
#define Sound_PlayEffect observed_sound
#define Touch_IsPressed is_pressed
#define Touch_IsReleased is_released
#define Touch_IsHeld is_held
#define Touch_GetPoint get_touch
#define Touch_IsPressedTwice twice
#define Ov002_GetListSelectionLimit choices
#define Ov002_GetCardListCount entries
#define Ov002_HitTestDialogButton hit_button
#define Ov002_GetDialogTop vertical
#define Ov002_ToggleCardText close_panel
#define Ov002_IsDialogChoiceEnabled valid
#define Ov002_DrawDialogChoice select_entry
#define Ov002_SortCardList sort_entry
#define Ov002_GetDisplayedListSelectionOrder chosen
#define Ov002_DrawListCardDetails refresh
#define Ov002_GetDialogChoicePosition coords
#define Ov002_HandleSliderTouch use_slider
#define pc_menu_state active_menu
#define pc_menu_slider active_slider
#include "pc/menu/menu_input.c"
#define CHECK(x) do{if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);}}while(0)
_Static_assert(offsetof(PcMenu,options)==0x194+12 && offsetof(PcMenu,buttons)==0x198+12 &&
    sizeof(PcMenuButton)==32 && offsetof(PcMenu,cursor)==0x60 && offsetof(PcMenu,f40)==0x40 &&
    offsetof(PcMenu,selection)==0x14 && offsetof(PcMenu,scroll)==0x28 &&
    offsetof(PcSliderState,active)==0x20 && offsetof(PcSliderState,position)==0x38 &&
    offsetof(Ov002Duel,phase)==0x1cf8 && offsetof(Keys,pressed)==0x54,"EUR fields");
static PcSliderState slider;
static PcMenu *owner;
static int x0,y0,mask;
typedef struct {int n,v[32];} Events;
static Events events;
static void event(int kind,int v){CHECK(events.n<31);events.v[events.n++]=kind;events.v[events.n++]=v;}
int observed_sound(int id,int a,int b,int c){CHECK(a==-1 && !b);event(c,id);return 1;}
unsigned is_pressed(void){return mask&1;}
unsigned is_held(void){return mask&2;}
unsigned is_released(void){return mask&4;}
int twice(void){return mask&8;}
void get_touch(int *x,int *y){*x=x0;*y=y0;}
int choices(void){return 1;}
int entries(void){return owner->count;}
int hit_button(PcMenuButton *b,int x,int y){return x/80==b-owner->buttons && y>143;}
int vertical(void *m){CHECK(m==owner);return mask&16;}
void close_panel(void *p){CHECK(p==gOv002_ActionMenu);event(4,0);}
int valid(PcMenu *m,int i){CHECK(m==owner);event(5,i);return mask&1;}
void select_entry(PcMenu *m,int i){CHECK(m==owner);event(6,i);}
void sort_entry(PcMenu *m,int i){CHECK(m==owner);event(7,i);}
int chosen(PcMenu *m,int i){CHECK(m==owner);event(8,i);return 1;}
void refresh(PcMenu *m){CHECK(m==owner);event(9,m->scroll);}
static PcMenuPoint point(PcMenu *m,int i){CHECK(m==owner);return (PcMenuPoint){48+i*32,80};}
void coords(PcMenuPoint *p,PcMenu *m,int i){*p=point(m,i);}
int use_slider(PcSliderState *p){CHECK(p==&slider);return x0>=240;}
PcMenu *active_menu(void){return owner;}
PcSliderState *active_slider(PcMenu *m){CHECK(m==owner);return &slider;}
/* EUR */
static void replay(PcMenu *s,int touch,int pc){
    owner=s;
    events=(Events){0};
    gOv002_DuelScene.busy=mask&20;
    gOv002_DuelScene.state=0;
    if(touch)(pc?Ov002_HandleDialogTouch:eur_a19a8)(s);
    else (pc?Ov002_HandleDialogKeys:eur_a1e60)(s);
    event(10,gOv002_DuelScene.busy);event(11,gOv002_DuelScene.state);
}
int main(void){
    CHECK(duel_records_load("duel-records.bin"));
    int modes[]={-7,-3,1,3,5,6,9,11},runs[2]={0};
    for(int k=0;k<8;k++)for(int t=0;t<2;t++)for(int i=0;i<(t?256*192*8:65536);i++){
        mask=t?((i/(256*192))|((i&3)<<3)):i>>7;
        x0=i%256;y0=i/256%192;
        gKeys.pressed=(i&7)|((i&8)<<7);
        gKeys.repeated=i&0xf0;
        gKeys.held=(i>>2)&0xc0;
        gSharedState.padd58[0xe64-0xd58]=(i>>9)&2;
        slider.active=i&1;slider.position=i%4;
        int mode=modes[k],count=mode==3?3+(i&1):mode==5?20:mode==6||mode==9?6:12;
        PcMenu a={.mode=mode,.index=i%count,.count=count,.options=3,.row=7,.f3c=1,.f40=(i>>4)&1,
                  .cursor=i%10,.selection=mode<0?i%3:i%4-1,.cancel=i%4-1,.scroll=i%5,.f50=i%31-15};
        for(int j=0;j<3;j++)a.buttons[j]=(PcMenuButton){.f0=1,.kind=(i/3+j)%18,.value=i%2};
        PcMenu b;
        memcpy(&b,&a,sizeof b);
        replay(&a,t,0);Events ref=events;
        replay(&b,t,1);
        CHECK(!memcmp(&a,&b,sizeof a) && !memcmp(&events,&ref,sizeof ref));runs[t]++;
    }
    printf("menu inputs %d keys %d touches\n",runs[0],runs[1]);
}
