/* Compare the canonical adapter to the six EUR bytes passed directly. */
#include "list_owner.h"
#include "command_queue.h"
#include "game/ov002_battle.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>

extern PcCommandQueue gOv002_CommandQueue;
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
#include "links/trigger_actions.h"
#include "battle/move.h"
#include "game/ov002_core.h"
extern u32 Ov002_MoveSlotsByEffect(Card021c1e44 *,u32,int,int);
extern int Ov002_RemoveSlotsFromPlay(PcTrigger *,u32,int);
extern int Ov002_SendSlotWithoutSourceId(PcTrigger *,int,int);
extern int Ov002_RemoveSlotFromPlay(PcTrigger *,int,int,int);
extern int Ov002_DestroySlot(PcTrigger *,int,int);
extern int Ov002_AiPrefersMonsterForSummonOrSet(int,int);
extern int Ov002_AiScoreFaceDownFlipMonster(int,int);
extern int Ov002_AiScoreFaceUpFlipMonster(int,int);
_Static_assert(sizeof(Ov002CardStats)==44,"EUR stats");
#define WORD(field,i) _Static_assert(offsetof(Ov002CardStats,field)==4*(i) && \
    _Generic(((Ov002CardStats*)0)->field,int:1,default:0),"signed EUR word")
WORD(unk10,4);
WORD(attack,5);
WORD(defense,6);
WORD(baseAttack,7);
_Static_assert(sizeof(Ov002Player)==0x868 && offsetof(Ov002Player,handCount)==12 &&
               offsetof(Ov002Player,slots[0].active)==56,"player row");

static int transfers(void){
    static Ov002Duel baseline;
    static LegacyEvents events;
    static PcCommandQueue commands;
    Ov002Duel *d=&gOv002_Duel;
    LegacyEvents *e=&gOv002_Chain;
    PcCommandQueue *q=&gOv002_CommandQueue;
    int cases=0,moved[7]={0};
    for(int op=0;op<7;op++)
    for(int side=0;side<2;side++)
    for(int slot=0;slot<=10;slot++)
    for(int variant=0;variant<32;variant++){
        u32 expected=0,mask=1u<<(16*side+slot);
        int flags=op==2 || op==4 || op==6 ? 0 : 2;
        for(int via=0;via<2;via++){
            memset(d,0,sizeof *d);
            memset(e,0,sizeof *e);
            *q=(PcCommandQueue){.active=1};
            d->turnPlayer=(variant>>3)&1;
            Ov002Slot *s=&d->players[side].slots[slot];
            s->card=(Ov002CardWord){.id=slot<5?4507:0x13f9,.index=3,.player=side};
            s->active=1;
            PcTrigger *t=&e->entries[32];
            *t=(PcTrigger){.id=4507,.side=variant&1,.flag14=(variant>>1)&1,
                           .flag4=(variant>>2)&1,.slot=variant&16?6:1};
            if(!via){
                Card021c1e44 card;
                memcpy(&card,t,sizeof card);
                CHECK(card.f0==t->id && card.field==t->slot && card.flag0==t->side);
                CHECK(card.flag14==t->flag14 && card.flag4==t->flag4);
                if(op==6){
                    t->id=0;
                    card.f0=0;
                }
                expected=Ov002_MoveSlotsByEffect(&card,mask,op<2 || op==6 ? 14:15,flags);
                if(op==6)t->id=4507;
                if(op==0 || op>=4)expected=(expected&mask)!=0;
                moved[op]+=expected!=0;
                baseline=*d;
                events=*e;
                commands=*q;
            }else{
                u32 actual;
                if(!op)actual=Ov002_DestroySlot(t,side,slot);
                else if(op==1)actual=Ov002_DestroySlots(t,mask);
                else if(op<4)actual=Ov002_RemoveSlotsFromPlay(t,mask,flags);
                else if(op<6)actual=Ov002_RemoveSlotFromPlay(t,side,slot,flags);
                else actual=Ov002_SendSlotWithoutSourceId(t,side,slot);
                CHECK(actual==expected && !memcmp(&baseline,d,sizeof baseline));
                CHECK(!memcmp(&events,e,sizeof events) && !memcmp(&commands,q,sizeof commands));
                cases++;
            }
        }
    }
    for(int i=0;i<7;i++)CHECK(moved[i]>0);
    printf("%d moves (%d %d %d %d %d %d %d accepted)\n",cases,moved[0],moved[1],moved[2],moved[3],moved[4],moved[5],moved[6]);
    return 0;
}
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=3;
    CardData_Load(gSave.language);
    Ov002Duel *d=&gOv002_Duel;
    memset(d,0,sizeof *d);
    for(int side=0;side<2;side++){
        for(unsigned n=0;n<=6;n++){
            d->players[side].handCount=n;
            d->players[1-side].handCount=6-n;
            CHECK(Ov002_AiPrefersMonsterForSummonOrSet(side,0x11c2)==(n<3));
            CHECK(Ov002_AiPrefersMonsterForSummonOrSet(side,0x11f5)==(n<3));
        }
        for(int slot=0;slot<5;slot++)
        for(int flip=0;flip<2;flip++)
        for(int active=0;active<2;active++){
            Ov002Slot *s=&d->players[side].slots[slot];
            s->card.id=flip?4507:5418;
            s->active=active;
            CHECK(Ov002_AiScoreFaceDownFlipMonster(side,slot)==(flip && !active));
            CHECK(Ov002_AiScoreFaceUpFlipMonster(side,slot)==(flip && active));
        }
    }
    CHECK(!transfers());
    CardData_Free();
    puts("28 hand gates and 80 flip predicates");
}
