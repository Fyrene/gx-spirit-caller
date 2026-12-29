#include <stdio.h>
#define Link_GetKind solo_kind
#define Duel_IsShadowDuel puzzle
#define Ov002_GetCardListCount entries
#define Ov002_IsDialogBlocking can_show
#define Ov002_SetActionMenuActive panel
#define pc_menu_slider test_bar
#define Ov002_InitDialogButton button
#define Ov002_DrawDialogFrame layout
#define Ov002_DrawDialogText caption
#define Ov002_DrawPhaseChoices phase_layout
#define Ov002_DrawTypeChoices grid
#define Ov002_DrawAttributeChoices slots
#define Ov002_DrawDieFaceChoices select_slot
#define Ov002_DrawDialogChoice select_entry
#define Ov002_MeasureLongestReply lines_for
#define Ov002_DrawReplyFrame rows_for
#define Ov002_InitDuelResults results
#include "pc/menu/open.c"
#include "records.h"
#include "card.h"
#include "resources.h"
#include "bg_banks.h"
#define CHECK(x) do{if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);}}while(0)
static int sample;
static PcSliderState slider;
static struct {int n,v[32];} events;
static void event(int a,int b){CHECK(events.n<=30);events.v[events.n++]=a;events.v[events.n++]=b;}
int solo_kind(void){return 0;}
int puzzle(void){return sample&1;}
int entries(void){return 1+sample%5;}
int can_show(void *m){CHECK(m);return sample&2;}
void panel(void *p,u16 v){CHECK(p==&gOv002_ActionMenu);event(1,v);}
PcSliderState *test_bar(PcMenu *m){CHECK(m);return &slider;}
void button(PcMenuButton *b,int x,int y,int k,int o,int v){
    *b=(PcMenuButton){.kind=k,.x=x,.y=y,.offset=o,.value=v};event(2,k);
}
void layout(PcMenu *m,int n){CHECK(m);event(3,n);}
void caption(PcMenu *m,uintptr_t text){CHECK(text==0x246);m->row=sample%6;event(4,m->row);}
void phase_layout(PcMenu *m){event(5,m->mode);}
void grid(PcMenu *m){event(6,m->mode);}
void slots(PcMenu *m){event(7,m->mode);}
void select_slot(PcMenu *m){event(8,m->mode);}
void select_entry(PcMenu *m,int i){CHECK(m);event(9,i);}
int lines_for(PcMenu *m){CHECK(m);return sample%4;}
void rows_for(PcMenu *m,int n){CHECK(m);event(10,n);}
void results(PcMenu *m){event(11,m->mode);}
/* EUR */
static struct {
    PcMenu menu;
    PcSliderState bar_state;
    unsigned char io[128],maps[4096],chars[64],calls[sizeof events];
    int result,state,busy,delay;
} snapshot[2];
static void run(int pc,int mode,unsigned bits){
    PcMenu *m=&snapshot[pc].menu;
    memset(m,0x55,sizeof *m);
    memset(&slider,0x33,sizeof slider);
    memset(&events,0,sizeof events);
    memset(host_io+4096,sample,128);
    gOv002_Duel.dialogResult=-1;
    gOv002_DuelScene.busy=sample%24;
    gOv002_DuelScene.state=gOv002_DuelScene.delay=0;
    memset(pc_bg_base(1)+0xf000,0x55,4096);
    memset(pc_bg_base(1)+0x10000,0x55,64);
    (pc?Ov002_OpenDialog:eur_open)(m,mode,0x246,bits);
    snapshot[pc].bar_state=slider;
    memcpy(snapshot[pc].io,host_io+4096,128);
    memcpy(snapshot[pc].maps,pc_bg_base(1)+0xf000,4096);
    memcpy(snapshot[pc].chars,pc_bg_base(1)+0x10000,64);
    memcpy(snapshot[pc].calls,&events,sizeof events);
    snapshot[pc].result=gOv002_Duel.dialogResult;
    snapshot[pc].state=gOv002_DuelScene.state;
    snapshot[pc].busy=gOv002_DuelScene.busy;
    snapshot[pc].delay=gOv002_DuelScene.delay;
}
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    int n=0,live=duel_live_bytes(0);
    for(int k=-1;k<=14;k++)for(sample=0;sample<(k==12?6:1024);sample++){
        unsigned bits=sample&255;
        if(k==4 && __builtin_popcount(bits&127)>3)continue;
        if(k==10)bits<<=16;
        gOv002_ActionMenu.preference=(sample>>3)%4;
        gOv002_Duel.phase=sample%7;
        gOv002_Duel.winner=(sample>>2)&1;
        gOv002_Duel.duelKind=(sample>>3)&3;
        gOv002_DuelInfo[1]=(sample>>5)&1;
        gOv002_PlayerTypes[gOv002_DuelInfo[1]]=(sample>>6)&1;
        gSharedState.padd58[0xe64-0xd58]=(sample>>6)&2;
        if(k==7)gOv002_Duel.records[bits].id=4000+bits;
        run(0,k==14?32:k,bits);run(1,k==14?32:k,bits);
        CHECK(!memcmp(snapshot,snapshot+1,sizeof snapshot[0]) && duel_live_bytes(0)==live);n++;
    }
    printf("%d solo menu opens\n",n);
}
