#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "board_message.h"
typedef struct { int side,slot,index,flags,a[3],b[3],count; } Trace;
static Trace trace;
static char *base;
static int Ov002_GetDuelEffectPosition(char *p,int a,int b,int c,void *v){
    assert(p==base && !trace.count++);
    trace.side=a;trace.slot=b;trace.index=c;
    int pos[]={a-5,b-15,c+3};
    memcpy(v,pos,sizeof pos);return 1;
}
static char slots[264];
#define gOv002_SpriteEffects ((Pair *)(void *)slots)
static void Ov002_StartSpriteEffect(void *array,int id,unsigned flags,void *a,void *b){
    assert(array==slots && id==0x49 && trace.count++==1);
    trace.flags=flags;memcpy(trace.a,a,12);memcpy(trace.b,b,12);
}
/* SOURCES */
int main(void){
    for(unsigned i=0;i<65536;i++)
    for(int step=0;step<4;step++){
        BoardMessage m={.step=step,.timer=123,.mode=12,.card_id=i&8191,.from={1,2,3}};
        unsigned short dst=i*73+11,src=i;
        memcpy(&m.source,&src,2);memcpy(&m.destination,&dst,2);
        _Alignas(8) char raw[0xd00];
        memcpy(raw,(char *)&m+8,sizeof raw);
        base=raw;trace=(Trace){0};
        int r=eur_move(raw);
        Trace e=trace;
        base=(char *)&m;trace=(Trace){0};
        assert(Ov002_UpdateCardMoveEffect(base)==r);
        assert(!memcmp(raw,base+8,sizeof raw) && !memcmp(&trace,&e,sizeof e));
    }
    puts("262144 board moves");
}
