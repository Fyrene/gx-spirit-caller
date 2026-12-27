/* Spatial Collapse limits field cards. Bubble Crash includes the hand.
 * Both selectors carry the original side in byte 0 and slot in byte 1. */
#include "list_owner.h"
#include "command_queue.h"
#include <stdio.h>
#include <string.h>
extern PcCommandQueue data_ov002_022ce950;
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
static int departures(void) {
    Ov002Duel *d=&data_ov002_022cf16c;
    LegacyEvents *events=&data_ov002_022ce288;
    PcCommandQueue *q=&data_ov002_022ce950;
    static const int ids[]={0x16df,0x1516,0x1764,0x1b21,0x12fb,0x1281};
    unsigned cases=0;
    for (unsigned effect=0;effect<6;effect++)
    for (int side=0;side<2;side++)
    for (int slot=0;slot<5;slot++)
    for (int variant=0;variant<2;variant++) {
        memset(d,0,sizeof *d);
        memset(events,0,sizeof *events);
        *q=(PcCommandQueue){.active=1};
        int victim=side^(effect==2 || effect==5);
        Ov002Player *p=&d->players[victim];
        p->slots[slot].card=(Ov002CardWord){.id=5019,.index=3,.player=victim};
        PcTrigger *t=&events->entries[32];
        *t=(PcTrigger){.id=ids[effect],.side=side,.slot=6,.target_count=1};
        t->target_slots[0]=victim|(slot<<1)|((6+victim)<<5);
        events->target=victim;
        d->replyValues[0]=victim|(slot<<8);
        int expected=0, moved=1;
        switch (effect) {
        case 0:
        case 1:
            events->result=0x7d;
            expected=0x7e;
            if (variant) {
                p->handCount=1;
                p->hand[0]=(Ov002CardWord){.id=5019,.index=8,.player=victim};
                d->replyValues[1]=16+victim;
                moved=!effect;
            }
            break;
        case 2:
            events->result=0x7e;
            d->selectionDone=variant;
            d->selectedAction=11;
            d->selectedPlayer=victim;
            d->selectedArea=0;
            d->selectedIndex=slot;
            expected=variant ? 0 : 0x7f;
            moved=variant;
            break;
        case 3:
            events->result=0x80;
            t->target_slots[0]+=variant<<6;
            expected=variant ? 0 : 0x7f;
            moved=!variant;
            break;
        case 4:
            p->slots[6].card=(Ov002CardWord){.id=t->id,.index=7,.player=side};
            t->copy=14+side;
            t->flag2=variant;
            p->slots[slot].chain=1;
            d->nodes[1].pair=0x12ea;
            moved=!variant;
            break;
        case 5:
            t->mode=3;
            t->flag2=variant;
            moved=!variant;
            break;
        }
        int result=pc_resolve_effect(t,NULL);
        if (result!=expected || d->leavingSlots!=(moved ? 1u<<(16*victim+slot) : 0))
            fprintf(stderr,"id=%x variant=%d side=%d slot=%d result=%d leaving=%x\n",
                    t->id,variant,side,slot,result,d->leavingSlots);
        CHECK(result==expected);
        CHECK(d->leavingSlots==(moved ? 1u<<(16*victim+slot) : 0));
        unsigned transfers=0;
        for (unsigned j=0;j<q->count;j++) {
            PcCommand cmd=q->entries[j];
            if (cmd.number!=0x40) continue;
            if (cmd.kind!=(victim|(slot<<1)) || cmd.id!=(victim|0x5c)) fprintf(stderr,"id=%x side=%d slot=%d kind=%x dest=%x flags=%x\n",t->id,side,slot,cmd.kind,cmd.id,cmd.flags);
            CHECK(cmd.kind==(victim|(slot<<1)) && cmd.id==(victim|0x5c));
            ++transfers;
        }
        CHECK(transfers==(unsigned)moved);
        if (effect==1 && variant) {
            CHECK(q->count && q->entries[0].number==0x3f);
            CHECK(q->entries[0].kind==(((16+victim)<<6)|0x16|victim));
            CHECK(q->entries[0].id==(0x5c|victim));
        }
        ++cases;
    }
    printf("departures=%u\n",cases);
    return 0;
}
int main(int argc, char **argv) {
    CHECK(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=3;
    CardData_Load(gSave.language);
    Ov002Duel *d=&data_ov002_022cf16c;
    LegacyEvents *events=&data_ov002_022ce288;
    unsigned cases=0, requests=0;
    for (int bubble=0;bubble<2;bubble++)
    for (int side=0;side<2;side++)
    for (int turn=0;turn<2;turn++)
    for (int slot=0;slot<=10;slot++)
    for (int n=4;n<=7;n++)
    for (int hand=0;hand<=2;hand++) {
        memset(d,0,sizeof *d);
        memset(events,0,sizeof *events);
        data_ov002_022ce950=(PcCommandQueue){.active=1};
        d->turnPlayer=turn;
        Ov002Player *p=&d->players[turn];
        p->handCount=hand;
        for (int j=0;j<n;j++)
            p->slots[j].card=(Ov002CardWord){.id=5019,.index=j+1,.player=turn};
        PcTrigger *t=&events->entries[32];
        *t=(PcTrigger){.id=bubble ? 0x1516 : 0x16df,.side=side,.slot=slot,.copy=32,.kind=3};
        events->result=0x80;
        CHECK(pc_resolve_effect(t,NULL)==0x7f && events->target==turn);
        events->result=0x7f;
        int eligible=n+(bubble ? hand : 0)>5 && (side==turn || (bubble && hand));
        CHECK(pc_resolve_effect(t,NULL)==(eligible ? 0x7e : 0x78));
        CHECK(d->requestActive==eligible);
        if (eligible) {
            CHECK(d->requestPlayer==turn && d->requestKind==18 && d->requestValues[0]==t->id);
            d->requestActive=0;
            events->result=0x7e;
            CHECK(pc_resolve_effect(t,NULL)==0x7d);
            CHECK(d->requestActive && d->requestPlayer==turn && d->requestKind==10);
            CHECK(d->requestValues[0]==t->id && d->requestValues[1]==(side|(slot<<8)));
            ++requests;
        }
        events->result=0x78;
        CHECK(pc_resolve_effect(t,NULL)==0x7f && events->target==(turn^1));
        CHECK(!pc_resolve_effect(t,NULL));
        ++cases;
    }
    printf("field limits=%u requests=%u\n",cases,requests);
    CHECK(!departures());
    CardData_Free();
    return 0;
}
