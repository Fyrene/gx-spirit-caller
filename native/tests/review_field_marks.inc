#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define NNS_G2dEntryOamManagerAffine submit_matrix
#define NNS_G2dEntryOamManagerOam submit_sprite
#ifdef ARROW
#include "pc/attack_arrow.c"
typedef Point Vec;
#else
/* PC */
#endif
typedef struct {int n,v[400];} Trace;
static Trace trace;
static int scenario;
static void record(int a,int b,int c,int d){
    assert(trace.n<=396);
    int args[]={a,b,c,d};memcpy(trace.v+trace.n,args,sizeof args);trace.n+=4;
}
char data_ov002_022d0f98[8];
u16 submit_matrix(void *p,const void *v){
    assert(p==data_ov002_022d0f98);
    int x[4];memcpy(x,v,16);record(x[0],x[1],x[2],x[3]);return scenario&31;
}
int submit_sprite(void *p,const void *v,int n){
    assert(p==data_ov002_022d0f98 && n==1);
    int word;u16 tile;memcpy(&word,v,4);memcpy(&tile,(char *)v+4,2);
    record(-1,word,tile,0);return 1;
}
void func_ov002_022a6e04(Vec *out,char *p,int a,int b,int c){
    assert(p);record(1,a,b,c);out->x=b*37-c;out->y=a*177+3*c-8;
}
#ifdef ARROW
int data_ov002_022cd73c[2];
Ov002Duel data_ov002_022cf16c;
static Point point(char *p,int a,int b,int c){
    Vec v;func_ov002_022a6e04(&v,p,a,b,c);return v;
}
int func_ov002_022a8694(char *p){assert(p);return scenario&1;}
unsigned Touch_IsHeld(void){return scenario&2;}
void Touch_GetPoint(int *x,int *y){*x=scenario&255;*y=scenario%192;}
u16 FX_Atan2Idx(int x,int y){record(2,x,y,0);return scenario;}
int func_ov002_021be2d8(int p,int i,int n){record(3,p,i,n);return scenario&(1<<i);}
void *func_ov002_022a6324(char *p,int a,int b,int c){record(4,a,b,c);return p;}
int func_ov002_0229d2c8(void *p){assert(p);return scenario&32;}
#elif defined(CURSOR)
unsigned short data_ov002_022d1a9c[1];
int data_ov002_022cd73c[2];
int func_ov002_022ae718(unsigned short *p){assert(p==data_ov002_022d1a9c);return scenario&1;}
int func_ov002_022a8694(char *p){assert(p);return scenario&2;}
unsigned Touch_IsHeld(void){return scenario&4;}
int func_ov002_022a6afc(struct Obj *p){assert(p);return scenario&8;}
int func_ov002_022a6bdc(char *p){assert(p);return scenario%257;}
#else
static Ov002CardWord cards[10];
void *func_ov002_021afb90(int i){assert(i>=0 && i<10);return cards+i;}
u32 Ov002_FindCard(u32 id){
    record(2,id,0,0);
    return (id&1)|((id%3==0?11:id%3==1?14:3)<<8)|((id%80)<<16);
}
int func_ov002_0229da1c(void *p,int i){assert(p);record(3,i,0,0);return 1;}
int func_ov002_0229d9f8(void *p,int i){assert(p);record(4,i,0,0);return scenario&1;}
#endif
/* EUR */
int main(void){
    int n=0;
#ifdef ARROW
    int ticks[]={0,1,63,127,128,129,255,256};
    for(scenario=0;scenario<65536;scenario++)
    for(int k=0;k<8;k++){
        PcFieldMenu m={.phase=k==4?scenario%5:3+k%2,.ticks=ticks[k],.cursor=scenario,
            .player=(scenario>>4)&1,.slot=scenario%5,.unk630=scenario&1,.unk634=scenario%8,
            .second=k&2?-1:scenario&31};
        data_ov002_022cd73c[1]=(scenario>>3)&1;
        for(int i=0;i<5;i++)data_ov002_022cf16c.players[m.player].slots[i].card.id=(scenario>>(i+5))&1;
        PcFieldMenu b=m;
        trace=(Trace){0};eur_arrow((char *)&m);Trace t=trace;
        trace=(Trace){0};func_ov002_022a9144(&b);
        assert(!memcmp(&t,&trace,sizeof t) && !memcmp(&m,&b,sizeof m));n++;
    }
#elif defined(CURSOR)
    for(scenario=0;scenario<65536;scenario++)
    for(int k=0;k<8;k++){
        data_ov002_022cd73c[1]=k&1;
        data_ov002_022d1a9c[0]=k!=0;
        data_ov002_022d0f2c.mode=k&2;
        gSharedState.frame=scenario/2;
        PcFieldMenu m={.angle=scenario,.cursor=scenario,.pressed=scenario*17+k,
            .timer=k==6?4:0,.missed=k==7,.mask={scenario*9973u,~(scenario*71u)}};
        for(int i=0;i<2;i++){m.hands[i].base=i+k;m.hands[i].count=(scenario+i)%11;}
        PcFieldMenu b=m;
        memset(host_palette+0x618,0xa5,12);
        trace=(Trace){0};eur_cursor((char *)&m);Trace t=trace;
        char pal[12];memcpy(pal,host_palette+0x618,12);memset(host_palette+0x618,0xa5,12);
        trace=(Trace){0};func_ov002_022a9d9c(&b);
        assert(!memcmp(&t,&trace,sizeof t) && !memcmp(&m,&b,sizeof m) && !memcmp(pal,host_palette+0x618,12));n++;
    }
#else
    for(scenario=0;scenario<256;scenario++)
    for(int timer=0;timer<=32;timer++)
    for(int count=0;count<10;count++)
    for(int src=0;src<2;src++){
        PcFieldMenu m={.angle=scenario};
        m.marks=(PcFieldMarks){.count=count,.active=count+1,.timer=timer,.selected=src?count+1:-1};
        for(int j=0;j<=count;j++){
            m.marks.entries[j]=(scenario+j)&255;
            cards[j]=(Ov002CardWord){.index=(scenario+j)&127,.player=j&1,.marked=(scenario+j)%5==0};
        }
        PcFieldMenu b=m;
        memset(host_io+0x1050,0xa5,8);
        trace=(Trace){0};eur_marks((Obj *)&m);Trace t=trace;
        char blend[8];memcpy(blend,host_io+0x1050,8);memset(host_io+0x1050,0xa5,8);
        trace=(Trace){0};func_ov002_022a96a8(&b);
        assert(!memcmp(&t,&trace,sizeof t) && !memcmp(&m,&b,sizeof m) && !memcmp(blend,host_io+0x1050,8));n++;
    }
#endif
    printf("%d field sprite pairs\n",n);
}
