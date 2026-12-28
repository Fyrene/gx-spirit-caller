#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "pc/battle/func_ov002_02297158.c"
#include <stdlib.h>
#include <setjmp.h>
static jmp_buf overrun;
static int observing_limit;
static _Noreturn void at_limit(void){
    assert(observing_limit);
    longjmp(overrun,1);
}
#define abort() at_limit()
#include "pc/replies/candidate.c"
#undef abort
Ov002Duel data_ov002_022cf16c;
LegacyEvents data_ov002_022ce288;
typedef struct {int n,v[1200];} Trace;
static Trace trace;
static int scenario,first,visits,kind,which,card_id,turn;
static PcTrigger other;
static void event(int op,int a,int b,int c){
    assert(trace.n<=1196);
    int args[]={op,a,b,c};memcpy(trace.v+trace.n,args,sizeof args);trace.n+=4;
}
static void capture(int op,void *p,void *q){
    assert(!q||q==&other);
    event(op,!!q,0,0);
    assert(trace.n<=1194);memcpy(trace.v+trace.n,p,24);trace.n+=6;
}
int Ov002_CountActiveCardsOf(int p,int id,int mode){event(20,p,id,mode);return scenario&(id==0x1256?1:2);}
int Ov002_CountInHand(int p,int id){event(21,p,id,0);return scenario&4;}
int Ov002_CountInDeck(int p,int id){event(22,p,id,0);return scenario&8;}
/* RULES */
static int hook(Card *c,Card *o){
    capture(1,c,o);
    if(which==1)return func_ov002_0229110c();
    if(which==2)return func_ov002_022912c8((HandlerCard *)c);
    return visits++==first;
}
/* TABLE */
static int probe(int p,int i,int id){
    assert(p==turn && i==visits++ && i<276 && id==(int)data_ov002_022c9ad0[i].card);
    return i==first;
}
#define func_ov002_02297158(p,r) probe(p,(r)-data_ov002_022c9ad0,(r)->card)
#include "pc/battle/func_ov002_02297d68.c"
#undef func_ov002_02297158
int Ov002_GetSlotCardId(int p,int i){event(2,p,i,0);return data_ov002_022cf16c.players[p].slots[i].card.id;}
int func_0203158c(int id){event(3,id,0,0);return !(scenario&16);}
int func_ov002_021fc1a0(Card *p,Card *q){capture(4,p,q);return !(scenario&32);}
int func_ov002_021fc3e8(Card *p,Card *q){capture(5,p,q);return !(scenario&64);}
int func_ov002_02297050(struct Card97050 *p){capture(6,p,NULL);return scenario&128;}
int Ov002_FindInHandById(int p,int id){event(7,p,id,0);return scenario&256?-1:79;}
int func_ov002_022819d4(int p){event(8,p,0,0);return !(scenario&512);}
void func_ov002_02259774(int a,int b,int c,int d){event(9,a,b,c);event(10,d,data_ov002_022cf16c.selectionPlayer,data_ov002_022cf16c.actionRunning);}
unsigned Card_GetType(int id){event(11,id,0,0);return scenario&1?23:1;}
unsigned Card_GetIcon(int id){event(12,id,0,0);return scenario&2?4:1;}
int Ov002_ListCards(int a,int b,int c){event(13,a,b,c);kind=c;return scenario&(c==13?1:2);}
int func_ov002_021afbc4(void){event(14,kind,0,0);return scenario&4;}
int func_ov002_021afbd4(int i){event(15,i,0,0);return card_id;}
int Ov002_FindInDeckById(int p,int id){event(16,p,id,0);return scenario&8?-1:79;}
int Ov002_FindLastInGraveById(int p,int id){event(17,p,id,0);return scenario&8?-1:109;}
void func_ov002_02259ee8(int a,int b,int c,int d){event(18,a,b,c);event(19,d,0,0);}
int Ov002_CountActiveCards(int id){assert(id==0x166c);return scenario&16;}
int Ov002_CanChangeBattlePosition(int p,int j){event(23,p,j,0);return j>=card_id%5;}
int Ov002_CanFlipSummon(int p,int j){event(24,p,j,0);return scenario&32;}
int Ov002_CountSpellsAndTraps(int p){event(25,p,0,0);return (scenario>>6)&3;}
int func_ov002_02280980(int p){event(26,p,0,0);return scenario&64?-1:0;}
int Ov002_CountFittingSlotsOf(void *c,int p){capture(27,c,NULL);event(28,p,0,0);return scenario&64;}
#define func_ov002_021fc1a0(p,q) func_ov002_021fc1a0((void *)(p),(void *)(q))
#define func_ov002_021fc3e8(p,q) func_ov002_021fc3e8((void *)(p),(void *)(q))
/* EUR */
_Static_assert(sizeof(Raw)==24 && sizeof(struct Player)==0x868,"views");
static int raw_hook(Raw *c,Raw *o){return hook((void *)c,(void *)o);}
static void compare(int mode,int row){
    Ov002Duel *d=&data_ov002_022cf16c;
    int r=0,n=0;Trace t;
    for(int pc=0;pc<2;pc++){
        d->selectionPlayer=-1;d->actionRunning=0;
        visits=trace.n=0;
        PcAiEntry rec={card_id,hook};
        struct Record raw={card_id,raw_hook};
        Request req={card_id,raw_hook};
        int v;
        if(!mode)v=pc?func_ov002_02297158(turn,&rec):eur_test(turn,&raw);
        else if(mode==3)v=pc?func_ov002_0228bcd0(turn,&rec,NULL):eur_reply(turn,&req,NULL);
        else if(mode==1)v=pc?func_ov002_0228bcd0(turn,&rec,&other):eur_reply(turn,&req,(Raw *)&other);
        else v=pc?func_ov002_02297d68(turn):eur_turn(turn);
        event(29,d->selectionPlayer,d->actionRunning,row);
        if(!pc){r=v;n=visits;t=trace;}
        else assert(v==r && n==visits && t.n==trace.n && !memcmp(t.v,trace.v,t.n*sizeof(int)));
    }
}
static void check_limit(void){
    const PcAiEntry rec={card_id,hook};
    trace.n=0;
    observing_limit=1;
    if(!setjmp(overrun)){
        (void)func_ov002_0228bcd0(turn,&rec,&other);
        assert(0);
    }
    observing_limit=0;
    assert(trace.n==4 && trace.v[0]==11);
}
static void no_previous(void){
    int pairs=0;
    for(turn=0;turn<2;turn++)for(int row=0;row<655;row++){
        card_id=reply_ids[row];
        for(int n=0;n<3;n++)for(int i=0;i<25;i++){
            scenario=i==24?7:1;first=i;which=0;
            data_ov002_022ce288.secondary_count=!!n;
            data_ov002_022ce288.entries[32]=(PcTrigger){.id=card_id,.side=turn^(n!=2)};
            for(int p=0;p<2;p++)for(int k=0;k<11;k++)
                data_ov002_022cf16c.players[p].slots[k]=(Ov002Slot){
                    .card={.id=card_id,.index=k+1,.player=p},.active=i!=24};
            data_ov002_022cf16c.players[turn].hand[79]=(Ov002CardWord){.id=card_id,.index=71,.player=turn};
            compare(3,row);
            pairs++;
        }
    }
    memset(&data_ov002_022ce288,0,sizeof data_ov002_022ce288);
    memset(&data_ov002_022cf16c,0,sizeof data_ov002_022cf16c);
    assert(pairs==98250);
    printf("%d null previous reply pairs\n",pairs);
}
static void reply_boundaries(void){
    LegacyEvents *e=&data_ov002_022ce288;
    int pairs=0;
    const u32 counts[]={17,18,32,48,65535,0x7fffffff,0x80000000,0x80000001,0xffffffff};
    for(turn=0;turn<2;turn++)for(int row=0;row<655;row++){
        card_id=reply_ids[row];
        scenario=1;first=which=0;
        for(int pos=0;pos<16;pos++){
            for(int j=0;j<16;j++){
                /* Near misses on side alone and on ID alone. */
                e->entries[32+j]=(PcTrigger){.id=card_id^(j!=pos && (j&1)),
                                              .side=turn^(j!=pos && !(j&1))};
            }
            for(unsigned k=0;k<sizeof counts/sizeof *counts;k++){
                e->secondary_count=counts[k];
                compare(1,row);
                /* Only Card_GetType and the final observation on early return.
                 * Negative counts must continue to the icon lookup. */
                if(counts[k]<=0x7fffffff)assert(trace.n==8 && trace.v[4]==29);
                else assert(trace.n>8 && trace.v[4]==12);
                pairs++;
            }
        }
        /* Without a matching record, the seventeenth access stays guarded. */
        e->secondary_count=17;
        e->entries[47].id=0;
        check_limit();
    }
    memset(e,0,sizeof *e);
    assert(pairs==188640);
    printf("%d signed and early duplicate pairs\n",pairs);
}
int main(void){
    no_previous();
    reply_boundaries();
    int n=0;
    for(int i=0;i<276;i++)raw_rows[i].id=data_ov002_022c9ad0[i].card;
    for(turn=0;turn<2;turn++){
        Ov002Player *own=&data_ov002_022cf16c.players[turn];
        for(int i=0;i<276;i++){
            card_id=raw_rows[i].id;
            own->hand[79]=(Ov002CardWord){.id=card_id,.index=71,.player=turn};
            for(int j=0;j<512;j++){
                scenario=j<24?0:j*37%1024;first=j%24;which=j>=24?real[i]:0;
                for(int p=0;p<2;p++)for(int k=0;k<11;k++){
                    Ov002Slot *slot=&data_ov002_022cf16c.players[p].slots[k];
                    slot->card=(Ov002CardWord){.id=card_id,.player=k&1,.index=j&255};
                    slot->flags=j<24?0:(j+k)%128;slot->active=j<24?1:(j+k)&1;
                }
                data_ov002_022ce288.secondary_count=j%17;
                if(j%17)data_ov002_022ce288.entries[31+j%17]=(PcTrigger){.id=j&8?card_id:0,.side=turn};
                compare(0,i);compare(1,i);n+=2;
            }
        }
        for(first=0;first<276;first++){compare(2,first);n++;}
        own->deck[79]=(Ov002CardWord){.index=42,.player=1};
        own->grave[109]=(Ov002CardWord){.index=99};
        for(card_id=0;card_id<=8191;card_id++)
        for(int j=0;j<16;j++){
            scenario=j<4?j*32:j<8?(j-4)*64+32:j==8?5:j==9?6:j==10?15:j==11?16:j==12?1:j==13?64:j==14?128:14;
            own->handCount=3+j%5;
            for(int i=0;i<5;i++){
                own->slots[i].card.id=card_id;
                own->slots[i].value=j&1;
            }
            compare(2,card_id);n++;
        }
    }
    printf("%d battle decision pairs\n",n);
}
