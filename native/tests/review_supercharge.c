/* Run the production dispatch and slot checks. The following trigger must
 * never determine whether the current attack event is eligible. */
#include "effects/effects.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>
extern int func_ov002_02257594(void *,void *);
extern u32 gOv002_Battle;
extern unsigned Card_GetType(int);
extern int Card_IsRoid(int);
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while(0)

#include "list_owner.h"
/* Compare raw callback semantics and the full activation gate, including
 * restoration of a caller's owner on all tested early exits. */
static int check_gate(PcTrigger *t,PcTrigger *other,int result)
{
    PcTrigger outer={.id=73};
    PcTrigger *prev=pc_swap_list_owner(&outer);
    int raw=func_ov002_02257594(t,other);
    int full=Ov002_CanActivateEffect(t,other);
    PcTrigger *after=pc_swap_list_owner(prev);
    if (after!=&outer || raw!=result || full!=(result!=0)) {
        fprintf(stderr,"%x kind=%u raw=%d full=%d expected=%d\n",t->id,t->kind,raw,full,result);
        return 0;
    }
    return 1;
}

static int related(void)
{
    /* A non-triggering record, then a record without a callback. */
    PcTrigger none={0},plain={.id=0x1b29};
    CHECK(!func_ov002_02257464(&none) && check_gate(&none,NULL,1));
    CHECK(func_ov002_02257464(&plain) && func_ov002_02257594(&plain,NULL)==1);
    for (int side=0;side<2;side++) for (int flags=0;flags<8;flags++) {
        Ov002Slot *slot=&data_ov002_022cf16c.players[side].slots[10];
        slot->active=flags&1;
        slot->card.id=0x1a0c;
        slot->flags=(flags&2?4:0)|(flags&4?64:0);
        PcTrigger outer={.id=73};
        PcTrigger *prev=pc_swap_list_owner(&outer);
        CHECK(Ov002_CanActivateEffect(&plain,NULL)==(flags==1));
        CHECK(pc_swap_list_owner(prev)==&outer);
        memset(slot,0,sizeof *slot);
    }
    /* Card of Sanctity compares copy identity, not only the card ID. */
    unsigned cases=0;
    for (unsigned side=0;side<2;side++)
    for (int deck=0;deck<=3;deck++)
    for (int i=0;i<11;i++)
    for (unsigned copy=0;copy<512;copy++) {
        Ov002Player *p=&data_ov002_022cf16c.players[side];
        memset(p->slots,0,sizeof p->slots);
        p->deckCount=deck;
        p->handCount=0;
        p->slots[i].card.id=0x1567;
        p->slots[i].card.index=copy/2;
        p->slots[i].card.player=copy%2;
        PcTrigger t={.id=0x1567,.side=side,.copy=copy};
        CHECK(check_gate(&t,NULL,0));
        t.copy^=1;
        CHECK(check_gate(&t,NULL,deck>=2));
        t.kind=0x23;
        CHECK(check_gate(&t,NULL,deck>=2));
        cases+=3;
    }
    printf("Sanctity=%u\n",cases);
    /* Divine Wrath passes the context only as an unused second
     * argument to 021ff354. Kind 35 isolates the target checks. */
    PcTrigger t={.id=0x1849,.kind=35};
    CHECK(check_gate(&t,NULL,0));
    const unsigned ids[]={0x12d3,0x147e,4507,0x1a5b};
    for (int i=0;i<4;i++) for (int slot=0;slot<32;slot++)
    for (int upper=0;upper<1024;upper++) {
        PcTrigger other={.id=ids[i],.location=(upper<<6)|(slot<<1)};
        int expected=i>=2 && slot!=13 && (slot<5 || i==2);
        CHECK(check_gate(&t,&other,expected));
    }
    puts("Divine Wrath=131073");
    return 0;
}

#include "effect_walk.h"
typedef struct { int seen, stop; } Visitor;

static int visit(Ov002Node *node,void *arg)
{
    Visitor *v=arg;
    if (node!=&data_ov002_022cf16c.nodes[1+v->seen]) return -1;
    v->seen++;
    node->next=0; /* EUR captures next before invoking the callback. */
    return v->seen==v->stop;
}

static int test_walk(void)
{
    unsigned count=0;
    for (int p=0;p<2;p++) for (int slot=0;slot<11;slot++)
    for (int mask=0;mask<16;mask++) for (int stop=0;stop<6;stop++) {
        unsigned best=65536;
        unsigned short values[]={65535,17,600,0};
        data_ov002_022cf16c.players[p].slots[slot].chain=stop?1:0;
        for (int i=0;i<4;i++) {
            unsigned short raw[]={mask&(1<<i)?0x1130:0x1131,0xffff,values[i],i==3?0:i+2};
            memcpy(&data_ov002_022cf16c.nodes[i+1],raw,sizeof raw);
            if (stop && raw[0]==0x1130 && values[i]<best) best=values[i];
        }
        CHECK(Ov002_GetLowestSteelScorpionValue(p,slot)==(unsigned short)best);
        Visitor v={0,stop};
        Ov002Node *found=func_ov002_021b42e4(p,slot,visit,&v);
        CHECK(v.seen==(stop>4?4:stop));
        CHECK(found==(stop && stop<=4?&data_ov002_022cf16c.nodes[stop]:NULL));
        count++;
    }
    printf("walk=%u\n",count);
    return 0;
}

#include "command_queue.h"
extern PcCommandQueue data_ov002_022ce950;
extern void Ov002_QueueMoveCopyDeckToGrave(int,int,int);
extern void Ov002_DestroyHandCard(int,int,Ov002CardWord *,int);
extern int Card_IsFusion(int);
extern int Card_IsMonster(int);

static int test_destinations(const DuelCardTables *cards)
{
    Ov002Duel *d = &data_ov002_022cf16c;
    PcCommandQueue *q = &data_ov002_022ce950;
    PcReactions *r = &data_ov002_022ce288.reactions;
    int fusion = 0;
    for (int i = 1; i < 1460 && !fusion; ++i) {
        int id = cards->properties[i][0] & 8191;
        if (Card_IsFusion(id)) fusion = id;
    }
    CHECK(fusion && !Card_IsFusion(4507));
    CHECK(Card_IsMonster(0x1a27) && !Card_IsMonster(0x1a1a));
    memset(d,0,sizeof *d);
    for (unsigned side = 0; side < 2; ++side)
    for (unsigned key = 0; key < 160; ++key)
    for (unsigned mode = 0; mode < 2; ++mode)
    for (unsigned variant = 0; variant < 6; ++variant) {
        int hand = variant >= 2;
        int banish = variant == 3 || variant == 4;
        int id = variant == 1 ? fusion : 4507;
        Ov002CardWord card = {.id = id, .index = key/2, .player = key&1};
        /* Macro Cosmos in the back row, or the monster in its own row.
         * A monster card placed in the back row must not count. */
        d->players[0].slots[5] = (Ov002Slot){.card.id = variant == 5 ? 0x1a27 : 0x1a1a,
                                            .active = variant == 3 || variant == 5};
        d->players[0].slots[0] = (Ov002Slot){.card.id = 0x1a27, .active = variant == 4};
        d->records[key].id = id;
        q->count = 0;
        *r = (PcReactions){0};
        if (hand) Ov002_DestroyHandCard(side,0,&card,mode);
        else Ov002_QueueMoveCopyDeckToGrave(side,key,mode);
        CHECK(q->count == 1 && r->count == 1);
        unsigned zone = banish ? 15 : 14;
        unsigned payload = key | side<<9 | (unsigned)hand<<10 | (side^mode)<<11 | zone<<12;
        if (r->kind[0] != (hand ? 30 : 28) || (r->value[0] & 65535) != payload)
            fprintf(stderr,"side %u key %u mode %u variant %u kind %u got %x expected %x\n",side,key,mode,variant,r->kind[0],r->value[0],payload);
        CHECK(r->kind[0] == (hand ? 30 : 28) && (r->value[0] & 65535) == payload);
        PcCommand c = q->entries[0];
        if (hand) {
            CHECK(c.number == (49 | side<<15) && c.kind == 11);
            CHECK(c.id == (zone | mode<<8) && c.flags == key);
        } else {
            CHECK(c.number == 63 && c.kind == (key<<6 | (variant ? 24 : 26) | side));
            CHECK(c.id == (92 | (key&1)) && c.flags == mode);
        }
    }
    printf("destinations=3840 fusion=%d\n",fusion);
    return 0;
}

#include "outcome.h"
static int outcomes(void)
{
    Ov002Duel *d=&data_ov002_022cf16c;
    unsigned cases=0;
    for (int side=0;side<2;++side)
    for (int turn=0;turn<2;++turn)
    for (int mask=0;mask<1024;++mask) {
        memset(d,0,sizeof *d);
        d->turnPlayer=turn;
        Ov002Player *own=&d->players[side], *other=&d->players[side^1];
        other->unk20=mask&1;
        own->unk20=!!(mask&2);
        own->handCount=mask&4 ? 5 : 4;
        for (int i=0;i<5;++i) {
            own->hand[i].id=0xfb7+i;
            own->slots[5+i].card.id=i ? 0x1496+i : 0x1468;
            own->slots[5+i].active=i<4 || (mask&8);
        }
        if (mask&16) {
            d->players[turn].slots[11].chain=1;
            d->nodes[1].pair=0x151e;
            d->nodes[1].kind=5;
        }
        if (mask&32) {
            d->nodes[2].next=own->slots[11].chain;
            own->slots[11].chain=2;
            d->nodes[2].pair=0x169c;
            d->nodes[2].kind=1;
        }
        own->unk28=!!(mask&64);
        other->lifePoints=mask&128 ? 0 : 1;
        own->lifePoints=2;
        d->timeUpTurn=3;
        d->turnCount=mask&256 ? 7 : 6;
        if (mask&512) own->slots[0].card.id=4507;
        int first=0;
        while (first<9 && !(mask&(1<<first))) ++first;
        const int reason[]={2,0,3,4,mask&512 ? 6 : 0,7,8,1,9,0};
        Ov002Duel expected=*d;
        expected.over=first==4;
        CHECK(func_ov002_021b0388(side)==reason[first]);
        CHECK(!memcmp(&expected,d,sizeof *d));
        ++cases;
    }
    printf("outcomes=%u\n",cases);
    return 0;
}
int main(int argc,char **argv)
{
    CHECK(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=3;
    CardData_Load(gSave.language);
    int roid=0;
    for (int i=1;i<1460;i++) {
        int id=cards.properties[i][0]&8191;
        if (Card_IsRoid(id) && Card_GetType(id)==7) { roid=id; break; }
    }
    printf("Roid=%d\n",roid);
    CHECK(roid && !Card_IsRoid(4507));
    unsigned checks=0, mismatch=0, positives=0;
    for (unsigned side=0;side<2;side++)
    for (unsigned attacker=0;attacker<2;attacker++)
    for (int deck=1;deck<=3;deck++)
    for (int slot=0;slot<5;slot++)
    for (int field=0;field<5;field++)
    for (int kind=17;kind<=19;kind++)
    for (int value=0;value<=2;value++)
    for (int next=0;next<=1;next++) {
        PcTrigger t[2]={{.id=0x1a5b,.side=side,.kind=kind,
                         .value=value==2?0x80000000u:(unsigned)value},{.id=next}};
        const PcEffect *e=func_ov002_02257464(t);
        CHECK(e && e->canActivate==Activate_Ov002_CanActivateSupercharge);
        gOv002_Battle=attacker;
        Ov002Player *p=&data_ov002_022cf16c.players[side];
        memset(p->slots,0,sizeof p->slots);
        p->deckCount=deck;
        if (field) {
            p->slots[slot].card.id=field==2?4507:roid;
            p->slots[slot].active=field!=3;
            if (field==4) p->slots[(slot+1)%5].card.id=4507;
        }
        int expected=kind==18 && value && attacker!=side && deck>=2 && field==1 ? 2 : 0;
        int actual=func_ov002_02257594(t,NULL);
        CHECK(check_gate(t,NULL,expected));
        positives+=expected!=0;
        mismatch+=actual!=expected;
        checks++;
    }
    CHECK(!related());
    CHECK(!test_walk());
    CHECK(!test_destinations(&cards));
    CHECK(!outcomes());
    CardData_Free();
    printf("Supercharge checks=%u eligible=%u mismatches=%u\n",checks,positives,mismatch);
    return mismatch!=0;
}
