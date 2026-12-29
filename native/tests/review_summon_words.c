#include "links/posture.h"
#include "trial/fusion.h"
#include "list_owner.h"
#include "game/ov002_selection.h"
#include <stdint.h>
#include <stdio.h>
extern unsigned char gOv002_Summon_Phase[];
extern int Ov002_RunSummonResponseEvent(int);
_Static_assert(sizeof(Ov002Selection)==0x1c && offsetof(Ov002Selection,list)==16,"selection");
_Static_assert(offsetof(LegacyEvents,secondary_count)==0x480 &&
               offsetof(LegacyEvents,reactions.count)==0x5d4,"events");
_Static_assert(sizeof(Ov002CardStats)==44 && offsetof(Ov002CardStats,baseAttack)==28 &&
               offsetof(Ov002CardStats,baseDefense)==32,"stats");
_Static_assert(sizeof(Ov002Player)==0x868 && offsetof(Ov002Player,slots)==48 &&
               sizeof(Ov002Slot)==20 && offsetof(Ov002Slot,value)==6,"slot");
#define CHECK(x) do { if(!(x)) {fprintf(stderr,"summon:%d %s\n",__LINE__,#x);return 1;} } while(0)
int main(void)
{
    Ov002Selection *s=&gOv002_Selection;
    LegacyEvents *e=&gOv002_Chain;
    CHECK((uintptr_t)&pc_fusion_work.count-(uintptr_t)e==0x6a4);
    CHECK((uintptr_t)&pc_fusion_work.value-(uintptr_t)e==0x6a8);
    CHECK((uintptr_t)gOv002_Summon_Phase-(uintptr_t)s==24);
    unsigned calls=0;
    for(u32 n=0;n<0x100000;n++){
        SummonPacket m={.id=n,.player=n>>9,.slot=n>>10,.flag14=n>>14,.flag15=n>>15,
                        .flag16=n>>16,.flag17=n>>17,.type=n>>18};
        CHECK(summon_payload(m)==n);
        if(m.slot>=5) continue;
        *s=(Ov002Selection){.player=m.player,.slot=m.slot,.phase=4,
            .part1=5,.part2=0x5a,.part3=0x96,.distinct=m.type,
            .flags=(m.flag16<<4)|m.flag17};
        *e=(LegacyEvents){0};
        Ov002Slot *row=gOv002_Duel.players[m.player].slots;
        row[m.slot]=(Ov002Slot){.card={.id=4007,.index=m.id>>1,.player=m.id},
            .active=0x8000|m.flag15,.value=0x4000|m.flag14};
        CHECK(!Ov002_RunSummonResponseEvent(25));
        CHECK(e->reactions.count==1 && e->reactions.value[0]==n && e->reactions.kind[0]==25);
        CHECK(s->phase==8 && s->part1==5 && s->part2==0x5a && s->part3==0x96);
        calls++;
    }
    printf("1048576 payloads, %u emitted reactions\n",calls);
    CHECK(calls==327680);
}
