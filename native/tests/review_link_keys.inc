#include "duel_setup.h"
extern int Ov002_IsSlotTargetedBySlot(int,int,unsigned,unsigned);
extern int Ov002_CheckSlotActivationProhibition(int,int,int);
_Static_assert(offsetof(LegacyEvents,depth)==1156 && offsetof(LegacyEvents,entries[32])==768 &&
    offsetof(LegacyEvents,list_ring)==0x498 && sizeof(PcTrigger)==24 &&
    offsetof(PcTrigger,target_slots)==8 && offsetof(PcTrigger,extra)==18,"EUR target records");
static int link_keys(void){
    LegacyEvents *e=&gOv002_Chain;
    unsigned cases=0;
    for(int row=0;row<16;row++) for(int idx=0;idx<133;idx++){
        memset(e,0,sizeof *e);
        unsigned owner=row&1,src=row%11,dst=idx%11,side=idx&1;
        PcTrigger *t=&e->entries[32+row];
        t->location=0xffc0|owner|(src<<1);
        t->rest[0]=0xfa00|(idx+1);
        t->extra=127;
        memset(t->target_slots,255,sizeof t->target_slots);
        memset(e->list_ring,255,sizeof e->list_ring);
        unsigned short key=0xffe0|(dst<<1)|side;
        if(idx<5) t->target_slots[idx]=key;
        else e->list_ring[(127+idx-5)%128]=key;
        e->depth=row;
        CHECK(!Ov002_IsSlotTargetedBySlot(side,dst,owner,src));
        e->depth=row+1;
        CHECK(Ov002_IsSlotTargetedBySlot(side,dst,owner,src));
        e->depth=16;
        CHECK(Ov002_IsSlotTargetedBySlot(256+side,256+dst,owner,src));
        CHECK(!Ov002_IsSlotTargetedBySlot(side,dst,owner^1,src));
        CHECK(!Ov002_IsSlotTargetedBySlot(side^1,dst,owner,src));
        CHECK(!Ov002_IsSlotTargetedBySlot(side,dst,owner,src+1));
        t->target_count--;
        CHECK(!Ov002_IsSlotTargetedBySlot(side,dst,owner,src));
        cases++;
    }
    memset(e,0,sizeof *e);
    Ov002Duel *d=&gOv002_Duel;
    int previous=gOv002_DuelInfo.local;
    unsigned decisions=0;
    for(int side=0;side<2;side++) for(int local=0;local<2;local++)
    for(int zone=4;zone<=10;zone++) for(int copy=0;copy<2;copy++)
    for(int index=0;index<=255;index+=85) for(int active=0;active<2;active++){
        memset(d,0,sizeof *d);
        gOv002_DuelInfo.local=local;
        Ov002Slot *ban=&d->players[1-side].slots[5];
        ban->card.id=0x1368;
        ban->active=active;
        ban->counter=0x12d3;
        d->players[side].slots[zone].card=(Ov002CardWord){.id=0x12d3,.player=copy,.index=index};
        int reject=zone>=5 && index && active;
        CHECK(Ov002_CheckSlotActivationProhibition(side,zone,0)==reject);
        CHECK(d->unk1d80==(reject && local==side?20:0));
        decisions++;
    }
    gOv002_DuelInfo.local=previous;
    memset(d,0,sizeof *d);
    printf("%u target positions, %u prohibition decisions\n",cases,decisions);
    return 0;
}
