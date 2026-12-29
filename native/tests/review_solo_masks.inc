#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "duel_trigger.h"
/* SOURCES */
Ov002Duel gOv002_Duel;
_Alignas(4) char data_ov002_022d016c[0xd00];
_Noreturn void pc_missing_link(const char *s){(void)s;abort();}
typedef struct { int n,v[24]; } Trace;
static Trace trace;
static void *owner;
static int mask;
static void record(int a,int b,int c,int d){
    int args[]={a,b,c,d};
    assert(trace.n<=20);
    memcpy(trace.v+trace.n,args,sizeof args);trace.n+=4;
}
int Ov002_CountFaceUpCardsOf(int p,int id){
    int i=trace.n/4;record(1,p,id,0);return (mask>>i)&1;
}
int Ov002_DestroySlots(void *p,int bits){assert(p==owner);record(2,bits,0,0);return 1;}
void Ov002_DisableSlotCopyAndShowNegation(int p,int i,int v){record(3,p,i,v);}
int Ov002_DrawCards(int p,int n){record(4,p,n,0);return 1;}
int Ov002_GetFittingSlots(void *p){assert(p==owner);record(5,0,0,0);return mask;}
void Ov002_QueueSetSlotCounter(int p,int i,int bits){record(6,p,i,bits);}
void Ov002_AddPlayerEffect(int p,int i,int a,int b){assert(b==0);record(7,p,i,a);}
static Trace take(void){ Trace t=trace; trace=(Trace){0};return t; }
static void compare(Trace expected){Trace t=take();assert(!memcmp(&expected,&t,sizeof t));}
int main(void){
    int n=0;
    for(int id=0;id<2;id++)
    for(int loc=0;loc<65536;loc++)
    for(mask=0;mask<32;mask++){
        PcTrigger t={.id=id?0x16a3:1,.location=loc};
        int turn=(loc>>1)&1,phase=((loc>>2)%6)-1;
        memcpy(data_ov002_022d016c+0xcec,&turn,4);
        memcpy(data_ov002_022d016c+0xcf8,&phase,4);
        int r=eur_02206eb0(&t);
        Trace e=take();
        assert(check_Ov002_CanActivateWithAllFiveDarkScorpions(&t,NULL)==r);compare(e);n++;
    }
    printf("%d activation pairs\n",n);
    int ids[]={0x12f5,0x12f6,0x12f7,0x131c,0x162a,0};
    n=0;
    for(int i=0;i<6;i++)
    for(int loc=0;loc<32;loc++)
    for(int v=0;v<512;v++)
    for(int other=0;other<4;other++){
        PcTrigger a={.id=ids[i],.location=loc},b={.location=other,.copy_bits=(v<<6)|((other>>1)<<2)};
        PcTrigger c=a,d=b;
        mask=v*65537;
        owner=&a;
        int r=eur_02216a08((struct Node *)&a,(struct Node *)&b);
        Trace e=take();owner=&c;
        assert(pc_call_Ov002_ResolveBlockEffectAndApplyFollowUp(&c,&d)==r);
        assert(!memcmp(&a,&c,sizeof a)&&!memcmp(&b,&d,sizeof b)&&d.index==v&&d.flag2);compare(e);n++;
    }
    printf("%d previous trigger pairs\n",n);
    n=0;
    for(int id=0;id<2;id++)
    for(int loc=0;loc<22;loc++)
    for(int v=0;v<512;v++)
    for(int count=0;count<=5;count++)
    for(int diff=0;diff<2;diff++){
        PcTrigger a={.id=id?0x1aa9:1,.location=loc,.target_base=count,.index=v};
        Ov002CardWord *card=&gOv002_Duel.players[a.side].slots[a.slot].card;
        card->player=(v^diff)&1;card->index=v>>1;
        for(int i=0;i<count;i++)a.target_slots[i]=(((v+i*7)&15)<<8)|((v>>4)&1);
        PcTrigger b=a;
        int r=eur_0221e194((struct Self *)&a); Trace e=take();
        assert(pc_call_Ov002_ResolveBlockSelectedZones(&b)==r && !memcmp(&a,&b,sizeof a));compare(e);n++;
    }
    printf("%d zone pairs\n",n);
}
