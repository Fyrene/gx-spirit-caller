/* Exercise both resolvers through the production dispatch. No test provider. */
#include "list_owner.h"
#include "command_queue.h"
#include "game/ov002_battle.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>

extern PcCommandQueue data_ov002_022ce950;
extern int data_ov002_022cd744[];
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)

static int run(int id,int side,int slot,int copy,int gate,int answer) {
    Ov002Duel *d=&data_ov002_022cf16c;
    LegacyEvents *events=&data_ov002_022ce288;
    PcCommandQueue *q=&data_ov002_022ce950;
    memset(d,0,sizeof *d);
    memset(events,0,sizeof *events);
    *q=(PcCommandQueue){.active=1};
    data_ov002_022cd744[side]=1;
    gOv002_Battle=(Ov002Battle){.player=1-side,.slot=3};
    Ov002Slot *trap=&d->players[side].slots[slot];
    trap->card=(Ov002CardWord){.id=id,.player=copy&1,.index=copy>>1};
    trap->active=1;
    PcTrigger *t=&events->entries[32];
    *t=(PcTrigger){.id=id,.side=side,.slot=slot,.kind=18,.copy=copy,.value=1};
    events->result=0x80;
    events->entries[31].value=events->entries[33].value=0;
    if (gate==1) t->flag2=1;
    if (gate==2) t->copy^=1;
    if (id==0x13f9) {
        if (gate==3) t->kind=17;
        if (gate==4) t->value=0;
        if (gate==5) gOv002_Battle.player=side;
        unsigned seed=123+copy+slot+17*answer;
        d->randomSeed=seed;
        int next=pc_resolve_effect(t,NULL);
        CHECK(!q->count && !d->requestActive);
        if (gate) {
            CHECK(!next && (unsigned)d->randomSeed==seed);
            return 0;
        }
        unsigned roll=seed*0x343fdu+0x269ec3u;
        CHECK(next==0x7f && (unsigned)d->randomSeed==roll);
        CHECK(d->dialogResult==(int)((roll>>30)&1));
        events->result=next;
        CHECK(pc_resolve_effect(t,NULL)==0x7e);
        CHECK(d->requestActive && d->requestKind==21 && d->requestPlayer==side);
        CHECK(d->requestValues[0]==slot && d->requestValues[1]==1+256*d->dialogResult);
        d->requestActive=0;
        d->replyValues[0]=!answer;
        d->replyValues[1]=answer;
        events->result=0x7e;
        CHECK(pc_resolve_effect(t,NULL)==10 && q->count==(unsigned)answer);
        if (answer) {
            PcCommand c=q->entries[0];
            CHECK(c.number==(((1-side)<<15)|54) && c.kind==0x703);
            CHECK(c.id==(side|(slot<<8)) && !c.flags);
        }
    } else {
        t->target_slots[2]=gate!=4;
        if (gate==3) d->flags|=1;
        CHECK(pc_resolve_effect(t,NULL)==(gate?0:0x78));
        CHECK(!q->count && !d->requestActive);
        if (gate) return 0;
        events->result=0x78;
        CHECK(pc_resolve_effect(t,NULL)==0x77);
        CHECK(d->requestActive && d->requestKind==18 && d->requestPlayer==1-side);
        CHECK(d->requestValues[0]==id && !d->requestValues[1]);
        events->result=0x77;
        CHECK(!pc_resolve_effect(t,NULL));
        events->result=0x7e;
        CHECK(pc_resolve_effect(t,NULL)==0x80);
        d->selectionDone=1;
        d->selectedAction=5;
        CHECK(pc_resolve_effect(t,NULL)==0x7f);
    }
    return 0;
}

int main(int argc,char **argv) {
    CHECK(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=3;
    CardData_Load(gSave.language);
    int copies[]={0,1,2,63,126,127};
    for (int side=0;side<2;side++) for (int slot=5;slot<10;slot++)
    for (int i=0;i<6;i++) {
        for (int gate=0;gate<6;gate++)
        for (int answer=0;answer<2;answer++)
            CHECK(!run(0x13f9,side,slot,copies[i],gate,answer));
        for (int gate=0;gate<5;gate++)
            CHECK(!run(0x12f3,side,slot,copies[i],gate,0));
    }
    CardData_Free();
    puts("720 Fairy Box and 300 Ultimate Offering cases");
    return 0;
}
