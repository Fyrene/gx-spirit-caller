#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "card.h"
#include "card_assets.h"
#include "records.h"
#include "links/dispatch.h"
#include "command_queue.h"
#include "fits/fits.h"

#define D data_ov002_022cf16c
#define E data_ov002_022ce288
#define R E.reactions
#define Q data_ov002_022ce950
extern PcCommandQueue Q;
extern void func_ov002_021e3354(u32,int,void *);
#include "links/trigger_actions.h"
static LegacyEvents events,reference;
static Ov002Duel duel,expected;
static PcCommandQueue queue,commands;

static void prepare(int p,int old,int pos,int id){
    memset(&D,0,sizeof D);
    memset(&E,0,sizeof E);
    memset(&Q,0,sizeof Q);
    D.turnPlayer=1-p;
    D.players[1-p].slots[1].card=(Ov002CardWord){.id=0xfa7,.index=5,.player=1-p};
    D.records[11-p].id=0xfa7;
    D.players[0].lifePoints=D.players[1].lifePoints=8000;
    D.players[1-p].slots[5].card=(Ov002CardWord){.id=id,.index=4,.player=1-p};
    D.records[8+1-p].id=id;
    PcTrigger hats={.id=0x1362,.side=p,.slot=5};
    int slots[]={4,0,2};
    for(int j=0;j<3;j++){
        hats.target_slots[j]=slots[j];
        int card=j==pos?0xfa7:0x1318;
        D.players[p].slots[slots[j]]=(Ov002Slot){
            .card={.id=card,.index=j+1,.player=p},.value=1};
        D.records[2*j+2+p].id=card;
    }
    hats.target_slots[4]=2*pos+2+p;
    E.result=120;
    E.attempt=old;
    assert(!pc_resolve_effect(&hats,NULL));
    assert(R.count==(old==2?2u:3u) && Q.count==1);
    unsigned n=0;
    for(int j=0;j<3;j++){
        if(j==pos && old==2)continue;
        assert(R.kind[n]==(j!=pos?8:old==0?11:9));
        assert(R.value[n]==(unsigned)(2*j+2+p+(p<<9)+(slots[j]<<10)+0x4000));
        n++;
    }
    events=E;duel=D;queue=Q;
}

int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    static DuelCardTables db;
    CardData_SetWork(&db);CardData_Load(-1);
    unsigned cases=0;
    for(int p=0;p<2;p++)for(int old=0;old<4;old++)for(int pos=0;pos<3;pos++)
    for(int dd=0;dd<2;dd++){
        int id=dd?0x192e:0x140f;
        prepare(p,old,pos,id);
        for(unsigned hi=0;hi<16384;hi++){
            E=events;D=duel;Q=queue;
            for(unsigned k=0;k<R.count;k++)R.value[k]|=hi<<18;
            unsigned first=R.kind[0]==11;
            func_ov002_021e3354(((u32)(1-p)<<31)|(5<<16)|id,9-p,NULL);
            PcTrigger *r=E.entries+32;
            assert(E.secondary_count==1 && r->id==id && r->kind==R.kind[first]);
            assert(r->value==R.value[first]);
            int slot=(r->value>>10)&15;
            int fits=dd?fit_Ov002_FitsSlotDDTrapHole(r,p,slot):fit_Ov002_FitsSlotShadowOfEyes(r,p,slot);
            assert(fits);
            Ov002_AddTarget(r,p,slot);
            if(dd){
                assert(fit_Ov002_FitsSlotDDTrapHole(r,1-p,1));
                Ov002_AddTarget(r,1-p,1);
            }
            assert(r->target_count==1+dd && r->target_base==1+dd);
            R.blocked=1;
            E.result=128;
            assert(!pc_resolve_effect(r,NULL));
            assert(Q.count==(dd?5u:3u));
            unsigned side=p<<15,other=(1-p)<<15;
            assert(Q.entries[0].number==(side|0x54) && Q.entries[1].number==(side|0x29));
            assert(Q.entries[2].number==(dd?(other|0x29):(side|0x34)));
            if(dd)assert(Q.entries[3].number==(other|0x31) && Q.entries[4].number==(side|0x31));
            assert(r->value==(events.reactions.value[first]|(hi<<18)));
            r->value=events.reactions.value[first];
            for(unsigned k=0;k<R.count;k++){
                assert(R.value[k]==(events.reactions.value[k]|(hi<<18)));
                R.value[k]=events.reactions.value[k];
            }
            if(!hi){reference=E;expected=D;commands=Q;}
            assert(!memcmp(&E,&reference,sizeof E));
            assert(!memcmp(&D,&expected,sizeof D));
            assert(!memcmp(&Q,&commands,sizeof Q));
            cases++;
        }
    }
    assert(cases==786432);
    printf("Hats replies %u equal\n",cases);
}
