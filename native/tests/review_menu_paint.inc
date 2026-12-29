#include <stdio.h>
#include <stdlib.h>
#include <string.h>
unsigned Touch_IsHeld(void);
#include "pc/menu/draw.c"
/* FOCUS */
#define CHECK(x) do{if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);}}while(0)
unsigned char host_io[8192];
Glob gSave;
static int sample;
static struct {u16 map[128];unsigned char parts[32][6];int calls[32],n,k;} events;
static void event(int n){CHECK(events.k<32);events.calls[events.k++]=n;}
int NNS_G2dEntryOamManagerOam(void *m,const void *o,int n){
    CHECK(m==gOv002_BoardOamManager && n==1 && events.n<32);
    memcpy(events.parts[events.n++],o,6);event(1);return 1;
}
unsigned Touch_IsHeld(void){return sample&1;}
int Ov002_GetDialogTop(ObjA16 *s){return s->f34-18;}
void Ov002_GetDialogButtonCentre(PcMenuPoint *p,PcMenuButton *b){p->x=b->x;p->y=b->y;}
void Ov002_GetDialogChoicePosition(PcMenuPoint *p,PcMenu *s,int i){p->x=16*i;p->y=s->row*8;}
void Ov002_LoadDialogCursor(PcMenu *s){CHECK(s->redraw);event(2);}
int Ov002_GetRemainingRitualLevel(void){return sample%13;}
unsigned short Ov002_GetSecondReplyValue(void){return sample%7;}
int Ov002_AcquireSmallCardTiles(Tbl *t,int n){CHECK(t==&gOv002_SmallCardCache);return (n+1)*128;}
void Ov002_DrawDialogChoice(PcMenu *s,int i){CHECK(i==s->index);event(3+i);}
void Ov002_DrawDuelResults(PcMenu *s){CHECK(s->mode==11);event(12);}
void Ov002_DrawCardListStrip(PcMenu *s){CHECK(s->mode<0);event(13);}
void Ov002_DrawDialogButton(PcMenuButton *b){event(20+b->kind);}
u16 *G2S_GetBG3ScrPtr(void){return events.map;}
void G2x_SetBlendAlpha_(volatile void *reg,int src,int dst,int a,int b){
    CHECK(reg==host_io+0x1050 && dst==63 && a+b==16);
    event(1000*src+100*dst+a);
}
/* EUR */
static void replay(PcMenu *s,int pc){
    memset(&events,0,sizeof events);
    memset(host_io+0x1000,sample,128);
    (pc?Ov002_DrawDialog:eur_draw)(s);
}
int main(void){
    _Static_assert(offsetof(PcMenu,icons)+2*64==0x114+12 && offsetof(PcMenu,buttons)==0x198+12,"menu");
    int modes[]={-7,1,3,4,5,6,7,9,11,12,32};
    int n=0;
    for(int k=0;k<11;k++)for(sample=0;sample<4096;sample++)for(int fade=0;fade<=16;fade++){
        int mode=modes[k],count=3+sample%3;
        PcMenu a={.active=sample%31!=0,.mode=mode,.count=count,.fade=fade,.scroll=sample%129,
            .index=sample%count,.selection=sample%4-1,.row=7,.f34=sample%20,.options=3,.redraw=(sample>>2)&1,
            .total=(sample>>3)&1,.mask=2<<(sample%20),.invalid=(sample>>5)&1,.cursor=(sample>>7)&1};
        a.bits=mode==32?12:(unsigned)(sample%2)<<16;
        for(int i=0;i<4;i++)a.icons[64+i]=0x1234+i;
        for(int i=0;i<3;i++)a.buttons[i]=(PcMenuButton){.kind=i,.f0=(sample>>6)&1,.f4=(sample>>1)&1,
            .state=sample%16,.x=sample%256,.y=sample%192};
        gOv002_DuelScene.state=(sample%11)?2:1;
        data_ov002_022d016c.x=sample%7;
        gOv002_DuelCardRecords[0].key=sample%63;
        gOv002_CardRotationAffines.f4=sample%32;
        gSave.b2=(sample>>3)&3;
        gSharedState.flags=sample;
        PcMenu b;
        memcpy(&b,&a,sizeof b);
        unsigned char ref[sizeof events],io[128];
        replay(&a,0);
        memcpy(ref,&events,sizeof ref);memcpy(io,host_io+0x1000,128);
        replay(&b,1);
        CHECK(!memcmp(&a,&b,sizeof a) && !memcmp(ref,&events,sizeof ref) && !memcmp(io,host_io+0x1000,128));
        n++;
    }
    printf("%d menu frames\n",n);
}
