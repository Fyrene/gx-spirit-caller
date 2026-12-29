#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "request/request.h"
#define D gOv002_Duel
Ov002Duel D;
int gOv002_PlayerTypes[2];
static int hit, picked;
typedef struct {int n,ev[90][5];} Log;
static Log logbook;
static int event(int t,int a,int b,int c,int d){
    int e[]={t,a,b,c,d};
    assert(logbook.n<90);
    memcpy(logbook.ev[logbook.n++],e,sizeof e);
    return 0;
}
int Ov002_FilterHandDiscardOrSend(int a,int b,int c){event(1,a,b,c,0);return c==hit;}
static const struct {int reference,kind; TargetFilter filter;} filters[]={
    {0x0226b2b8,9,Ov002_FilterHandDiscardOrSend}
};
int Ov002_ShowHandCardPrompt(int x){return event(2,x,0,0,0);}
void Ov002_BeginEventGroup(void){event(3,0,0,0,0);}
void Ov002_EndEventGroup(void){event(4,0,0,0,0);}
void Ov002_StartKind9CardSelection(int x){event(5,x,0,0,0);}
int Ov002_IsTargetPicked(void){event(6,picked,0,0,0);return picked;}
int Ov002_StartScreenCommand(int a,int b,int c,int d){return event(7,a,b,c,d);}
void Ov002_AiPickTarget(int a,int b,TargetFilter f){
    assert(f==Ov002_FilterHandDiscardOrSend);
    event(8,a,b,0,0);
}
void Ov002_DiscardHandCard(int a,int b,int c){event(9,a,b,c,0);}
void Ov002_DiscardHandCardForHandLimit(int a,int b){event(10,a,b,0,0);}
void Ov002_DiscardHandCardAsCost(int a,int b){event(11,a,b,0,0);}
void Ov002_SendHandCardAsCost(int a,int b){event(12,a,b,0,0);}
void Ov002_SendHandCardToGrave(int a,Ov002CardWord *b,int c){
    assert(b==&D.players[a].hand[hit]);
    event(13,a,hit,c,0);
}
/* SOURCE */
static int pairs;
static int step(int side,int count,int flags){
    Ov002Duel before=D;
    memset(&logbook,0,sizeof logbook);
    int expected=eur(side,count,flags);
    Ov002Duel after=D;
    Log trace=logbook;
    D=before;
    memset(&logbook,0,sizeof logbook);
    int got=Ov002_RunHandDiscardOrSendRequest(side,count,flags);
    assert(expected==got && !memcmp(&after,&D,sizeof D));
    assert(!memcmp(&trace,&logbook,sizeof trace));
    pairs++;
    return got;
}
int main(void){
    for(int s=0;s<2;s++) for(int ai=0;ai<2;ai++)
    for(int f=0;f<256;f++) for(int n=0;n<=80;n++)
    for(int mode=0;mode<3;mode++){
        memset(&D,0,sizeof D);
        D.players[s].handCount=n;
        gOv002_PlayerTypes[s]=ai;
        hit=mode==0?-1:mode==1?0:n-1;
        D.selectedIndex=(int[]){0,n,n+1}[mode];
        if(step(s,2,f)){assert(!n || hit<0);continue;}
        for(int left=2;left;left--){
            assert(!step(s,2,f) && D.requestState==3);
            picked=0;
            assert(!step(s,2,f) && D.requestState==1);
            assert(!step(s,2,f) && D.requestState==2);
            assert(!step(s,2,f) && D.requestState==3);
            picked=1;
            D.selectedIndex=hit;
            assert(!step(s,2,f) && D.requestState==4);
            assert(!step(s,2,f) && D.replyValues[1]==left-1);
        }
        assert(step(s,2,f));
    }
    printf("hand retry %d paired steps\n",pairs);
}
