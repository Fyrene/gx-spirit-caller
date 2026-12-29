/* Capture damage and recovery at the queue boundary. No game state is
 * forced in the executable. Actual move consumption is checked separately. */
#include "list_owner.h"
#include "links/trigger_actions.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "%d %s\n", __LINE__, #x); abort(); } } while (0)

LegacyEvents gOv002_Chain;
typedef struct { int op, side, amount, check, source; } Action;
static Action actions[5];
static unsigned used;
static int changes[2];
static PcTrigger *current;
static void append(Action a) {
    CHECK(used < 5);
    actions[used++] = a;
}
int Ov002_QueueLoseLifePointsByEffect(int side, int value, int check, int source) {
    append((Action){1,side,value,check,source});
    return 17;
}
void Ov002_RequestDiscard(int side,int n,int first,int second) {
    append((Action){2,side,n,first,second});
}
void Ov002_QueueGainLifePoints(int side,int amount) {
    append((Action){3,side,amount,0,0});
}
void Ov002_ComputeEffectLifePointChanges(void *p,int *out) {
    CHECK(p == current && !used);
    memcpy(out,changes,sizeof changes);
}
void Ov002_BeginEventGroup(void) { append((Action){.op=4}); }
void Ov002_EndEventGroup(void) { append((Action){.op=5}); }
extern int Ov002_ResolveLifePointChanges(PcTrigger *, int);

/* The original EUR declaration spans the first four bytes of the next
 * trigger. Compile it unchanged with its own narrow queue prototype. */
#undef Ov002_QueueLoseLifePointsByEffect
#define Ov002_QueueLoseLifePointsByEffect eur_queue_damage
#define Ov002_DealEffectDamage eur_deal_damage
#include "../../src/overlay002/Ov002_DealEffectDamage.c"
#undef Ov002_DealEffectDamage
int eur_queue_damage(int side,int amount,int check,u16 id) {
    return observe_Ov002_QueueLoseLifePointsByEffect(side,amount,check,id);
}
_Static_assert(sizeof(Card) == 28 && sizeof(PcTrigger) == 24, "EUR linked record");

static unsigned replies(void) {
    const int effects[] = {0,0x156e,0x15a7,0x15ab,0x198f,65535};
    const int amounts[] = {0,1,300,8000,65535,65536};
    unsigned tests = 0;
    for (unsigned index = 0; index < 48; ++index)
    for (unsigned bits = 0; bits < 32; ++bits)
    for (unsigned e = 0; e < 6; ++e)
    for (unsigned a = 0; a < 6; ++a) {
        if (index == 47 && (bits&1)) continue;
        PcTrigger *t = &gOv002_Chain.entries[index];
        *t = (PcTrigger){.id=4507,.side=bits>>1,.flag14=bits>>2,.flag5=bits,
                         .value=0x198f156e};
        int side = (bits>>3)&1;
        if (index < 47) t[1] = (PcTrigger){.id=effects[e],.side=bits>>4};
        Card raw = {0};
        size_t bytes = index < 47 ? sizeof raw : sizeof *t;
        memcpy(&raw,t,bytes);
        used = 0;
        int want = eur_deal_damage(&raw,side,amounts[a]);
        unsigned calls = used;
        Action event = actions[0];
        used = 0;
        int got = Ov002_DealEffectDamage(t,side,amounts[a]);
        CHECK(got == want && !memcmp(t,&raw,bytes) && calls == used && used <= 1);
        CHECK(!used || !memcmp(&event,actions,sizeof event));
        ++tests;
    }
    return tests;
}

static unsigned order(void) {
    unsigned tests = 0;
    int values[] = {-65535,-8000,-1,0,1,8000,65535};
    for (int side = 0; side < 2; ++side)
    for (int i = 0; i < 7; ++i)
    for (int j = 0; j < 7; ++j) {
        PcTrigger t = {.side=side,.id=4507};
        changes[0] = values[i];
        changes[1] = values[j];
        current = &t;
        used = 0;
        CHECK(!Ov002_ResolveLifePointChanges(&t,0));
        CHECK(actions[0].op == 4 && actions[used-1].op == 5);
        unsigned cursor = 1;
        int sequence[] = {side^1,side,side,side^1};
        for (int k = 0; k < 4; ++k) {
            int target = sequence[k], value = changes[target];
            if (k < 2 ? value >= 0 : value <= 0) continue;
            CHECK(cursor < used);
            Action x = actions[cursor++];
            CHECK(x.op == (k < 2 ? 1 : 3) && x.side == target && x.amount == abs(value));
        }
        CHECK(cursor+1 == used);
        ++tests;
    }
    return tests;
}
#include "command_queue.h"
#include <stddef.h>
_Static_assert(offsetof(PcCommandQueue,active)==0x80c &&
               offsetof(PcCommandQueue,next)==0x810 &&
               offsetof(PcCommandQueue,other)==0x814,"EUR queue");
PcCommandQueue gOv002_CommandQueue;
struct { int a,b,c; } gOv002_Battle;
struct { int a,player; } gOv002_DuelInfo;
extern int Ov002_GetDuelRecord(int);
extern void Ov002_SetDuelRecord(int,int);
extern void Ov002_ChangeLifePoints(int);
static int busy, posted, screens[4][4], count;
int Ov002_StartScreenCommand(int id,int side,int delta,int kind) {
    CHECK(count<4);
    int input[]={id,side,delta,kind};
    memcpy(screens[count++],input,sizeof input);
    return 1;
}
int Ov002_IsScreenCommandBusy(int n) {
    CHECK(n==(count==2 ? 73 : 14));
    return busy;
}
void Ov002_AppendSlotEffect(int side,int slot,int kind,int id,int amount) {
    CHECK(slot==11 && kind==33 && id==0x14c0);
    CHECK(side==screens[0][1] && amount==-screens[0][2]);
    ++posted;
}
static unsigned commands(void) {
    static const int cards[]={4507,0x16ec,0x1725,0x1729,0x1985,0x1986,0x1b2e,0x1b2f};
    static const int life[]={0,1,7999,8000}, amounts[]={0,1,8000,65535};
    PcCommandQueue *q=&gOv002_CommandQueue;
    Ov002Duel *d=&gOv002_Duel;
    unsigned cases=0;
    for (int flags=0;flags<32;++flags)
    for (int kind=0;kind<3;++kind)
    for (int c=0;c<8;++c)
    for (int i=0;i<4;++i)
    for (int j=0;j<4;++j) {
        int side=flags&1, gain=(flags>>1)&1, local=(flags>>2)&1;
        int turn=(flags>>3)&1, battle=flags>>4;
        int lp=life[i], delta=gain ? amounts[j] : -amounts[j];
        int lethal=lp>0 && lp+delta<=0;
        int final=lp && lp+delta>0 ? lp+delta : 0;
        for (int k=0;k<=55;++k) if (k!=53) Ov002_SetDuelRecord(k,0);
        gOv002_DuelInfo.player=local;
        gOv002_Battle.c=battle;
        d->turnPlayer=turn;
        d->lethalCard=0;
        d->players[side].lifePoints=lp;
        d->players[side^1].lifePoints=8000;
        d->players[side^1].unk28=0;
        q->current=(PcCommand){side<<15,amounts[j],kind,cards[c]};
        q->active=1;
        q->other=75;
        posted=count=q->next=0;
        Ov002_ChangeLifePoints(gain);
        CHECK(d->lethalCard==(lethal ? cards[c] : 0));
        CHECK(d->players[side^1].unk28==(lethal && battle && c ? cards[c] : 0));
        for (int phase=1;phase<=4;++phase) {
            CHECK(q->next==phase && q->active && d->players[side].lifePoints==lp);
            if (phase!=3) {
                busy=1;
                Ov002_ChangeLifePoints(gain);
                CHECK(q->active && q->next==phase && d->players[side].lifePoints==lp);
                busy=0;
            }
            if (phase==2) {
                for (int k=0;k<10;++k) {
                    CHECK(q->next==2 && q->other==k);
                    Ov002_ChangeLifePoints(gain);
                }
                CHECK(q->other==10 && q->next==2);
            }
            Ov002_ChangeLifePoints(gain);
        }
        int expected[][4]={{14,side,delta,(kind<<8)|1},{73,side,delta,kind},
                           {14,side,delta,kind<<8},{8,0,0,0}};
        CHECK(count==4 && !memcmp(screens,expected,sizeof expected));
        CHECK(!q->active && d->players[side].lifePoints==final);
        CHECK(posted==(kind==2 && side==turn));
        CHECK(Ov002_GetDuelRecord(55)==(side!=local && delta<0 && lp==-delta));
        CHECK(Ov002_GetDuelRecord(54)==(side==local && delta<0));
        CHECK(Ov002_GetDuelRecord(18)==(side==local && delta>0 ? delta : 0));
        ++cases;
    }
    return cases;
}
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
int main(int argc,char **argv) {
    CHECK(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=3;
    CardData_Load(gSave.language);
    unsigned records = replies();
    printf("damage records=%u ordered effects=%u\n",records,order());
    printf("life commands=%u\n",commands());
    CardData_Free();
    return 0;
}
