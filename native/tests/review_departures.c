#include "list_owner.h"
#include "state/departure.h"
#include "command_queue.h"
#include "game/ov002_battle.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>
extern PcCommandQueue data_ov002_022ce950;
extern int eur_Ov002_QueueDestroyCardInBattleBuffer(Card021c1e44 *,int);
extern void eur_Ov002_SendBattleDestroyedMonster(Ov002Slot *,u32);
extern int eur_Ov002_QueueSlotDeparture(int,int,int,int,int);
extern void *eur_func_ov002_021b4354(Ov002Slot *,PcEffectVisitor,void *);
extern int eur_func_ov002_021d9778(Ov002Node *,void *);
_Static_assert(offsetof(Ov002Slot,chain)==10 && sizeof(Ov002Slot)==20 &&
    sizeof(Ov002Node)==8 && sizeof(Card021c1e44)==4,"departure layout");
extern int Card_IsToken(int);
static unsigned rows[5],commands[4],triggers[4];
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s %u/%u/%u/%u/%u\n",__LINE__,#x,rows[0],rows[1],rows[2],rows[3],rows[4]);return 1;} } while(0)
typedef struct {
    Ov002Duel duel;
    Ov002Battle battle;
    LegacyEvents events;
    PcCommandQueue queue;
    Card021c1e44 request;
    int result;
} Result;
static Result expected,actual;
static void capture(Result *r){
    r->duel=data_ov002_022cf16c;
    r->battle=gOv002_Battle;
    r->events=data_ov002_022ce288;
    r->queue=data_ov002_022ce950;
}
static void reset(void){
    memset(&data_ov002_022cf16c,0,sizeof data_ov002_022cf16c);
    gOv002_Battle=(Ov002Battle){0};
    data_ov002_022ce288=(LegacyEvents){0};
    data_ov002_022ce950=(PcCommandQueue){.active=1};
}
static int compare(int op,int side,int pos,int bits,int flags,int id){
    for(int pc=0;pc<2;pc++){
        reset();
        Result *r=pc?&actual:&expected;
        Ov002Duel *d=&data_ov002_022cf16c;
        int idx=bits&1,other=(bits>>1)&1,kind=11+((bits>>2)%5);
        int player=side^idx;
        int cause=(bits&16)?0x1316:0;
        gOv002_Battle=(Ov002Battle){.player=player,.other=1-player,.slot=idx?4:pos,.otherSlot=idx?pos:3};
        Ov002Slot *slot=&d->players[side].slots[pos];
        slot->card=(Ov002CardWord){.id=id,.player=other,.index=(bits*7+pos)%128};
        slot->value=bits&1;
        slot->active=other;
        d->removeInstead=(bits+pos)%16;
        d->players[0].lifePoints=d->players[1].lifePoints=8000;
        d->players[0].handCount=3;
        d->players[1].handCount=7;
        d->records[slot->card.index*2+other].id=id;
        gOv002_SavedBattleSlots[idx]=*slot;
        r->request=(Card021c1e44){.f0=4000,.flag0=other};
        r->result=0;
        u32 event=(slot->card.index*2+other)|(side<<9)|(pos<<10)|(idx<<14)|
                   (1<<15)|(other<<17)|(other<<18)|(kind<<19);
        if(op==0){
            r->result=(pc?Ov002_QueueDestroyCardInBattleBuffer:eur_Ov002_QueueDestroyCardInBattleBuffer)(&r->request,idx);
        }else if(op==1){
            (pc?Ov002_SendBattleDestroyedMonster:eur_Ov002_SendBattleDestroyedMonster)(slot,event);
        }else if(op==2){
            r->result=(pc?Ov002_QueueSlotDeparture:eur_Ov002_QueueSlotDeparture)(side,pos,kind,flags,cause);
        }else{
            int source=(bits&16)?side:1-side;
            Ov002Node node={.kind=bits%16,.pair=(pos<<8)|source};
            DepartureEvent context={.raw=event};
            d->players[source].slots[pos].card=slot->card;
            r->result=(pc?func_ov002_021d9778:eur_func_ov002_021d9778)(&node,&context);
        }
        capture(r);
    }
    CHECK(!memcmp(&expected,&actual,sizeof actual));
    commands[op]+=actual.queue.count!=0;
    triggers[op]+=actual.events.primary_count!=0;
    rows[op]++;
    return 0;
}
typedef struct { int stop,n; unsigned order[255]; } Walk;
static int visit(Ov002Node *node,void *arg){
    Walk *w=arg;
    w->order[w->n++]=node-data_ov002_022cf16c.nodes;
    node->next=0;
    return w->n==w->stop;
}
static int walks(void){
    Ov002Duel *d=&data_ov002_022cf16c;
    for(int n=0;n<=255;n++) for(int stop=0;stop<4;stop++){
        Walk w[2]={0};
        for(int pc=0;pc<2;pc++){
            w[pc].stop=stop==0?0:stop==1?1:stop==2?2:n;
            for(int i=1;i<=n;i++) d->nodes[i].next=i-1;
            Ov002Slot s={.chain=n};
            void *hit=pc?func_ov002_021b4354(&s,visit,w+pc):eur_func_ov002_021b4354(&s,visit,w+pc);
            int k=w[pc].stop;
            CHECK(hit==((k && k<=n)?&d->nodes[n-k+1]:NULL));
            CHECK(w[pc].n==(k && k<=n?k:n));
        }
        CHECK(!memcmp(w,w+1,sizeof *w));
        rows[4]++;
    }
    return 0;
}
#include "review_hand_events.inc"
#include "review_dependents.inc"
#include "review_departure_effects.inc"
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    CardData_Load(1);
    CHECK(!walks());
    const int flags[]={0,1,2,3,8,11,0x1000,0x10002};
    int token=4000;
    while(token<7040 && !Card_IsToken(token)) token++;
    CHECK(token<7040);
    const int ids[]={0,4000,4507,0x16f8,0x18d1,token};
    for(int side=0;side<2;side++) for(int pos=0;pos<10;pos++)
    for(int b=0;b<32;b++) for(int k=0;k<6;k++){
        if(pos<5) CHECK(!compare(0,side,pos,b,0,ids[k]));
        CHECK(!compare(1,side,pos,b,0,ids[k]));
        for(int f=0;f<8;f++) CHECK(!compare(2,side,pos,b,flags[f],ids[k]));
        CHECK(!compare(3,side,pos,b,0,ids[k]));
        if(pos<5){
            CHECK(!compare(2,side,pos,b,0x20,ids[k]));
            CHECK(!compare(2,side,pos,b,0x40010,ids[k]));
        }
    }
    for(int op=0;op<4;op++){
        printf("operation %d: %u nonempty queues, %u primary lists\n",op,commands[op],triggers[op]);
        if(op<3) CHECK(commands[op]>0 && commands[op]<rows[op]);
    }
    CHECK(triggers[3]==20 && commands[3]==0);
    CHECK(!hand_events());
    CHECK(!linked_departures());
    CHECK(!departure_effects());
    CardData_Free();
    printf("EUR matches: %u buffers, %u destroyed, %u slots, %u callbacks, %u walks\n",rows[0],rows[1],rows[2],rows[3],rows[4]);
    return 0;
}
