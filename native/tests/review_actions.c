/* Trigger actions via the production global target ring and command queue. */
#include "list_owner.h"
#include "command_queue.h"
#include "game/ov002_battle.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>

extern PcCommandQueue data_ov002_022ce950;
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
#include "links/trigger_actions.h"
extern u16 data_ov002_022ce720[128];

static int presence(void){
    Ov002Duel *d=&data_ov002_022cf16c;
    int seen=0;
    memset(d,0,sizeof *d);
    for(int start=0;start<128;start++)
    for(int idx=0;idx<133;idx++)
    for(int mode=0;mode<9;mode++){
        unsigned side=(idx^start)&1,slot=mode==5?11:(start+idx)%11;
        unsigned copy=mode==6?256:(start*31+idx)%256,kind=(start+idx)%4;
        unsigned target=side+2*slot+32*copy+16384*kind;
        PcTrigger t={.extra=start,.target_count=idx,.target_base=idx};
        if(mode==0)t.target_base++;
        else if(mode!=1)t.target_count++;
        memset(data_ov002_022ce720,255,256);
        if(idx<5)t.target_slots[idx]=target;
        else data_ov002_022ce720[(start+idx-5)&127]=target;
        if(slot<11)d->players[side].slots[slot].card=(Ov002CardWord){
            .id=mode==2?0:4507,.index=copy/2,.player=(copy&1)^(mode==3)};
        if(copy<256)d->records[copy].count=kind^(mode==4);
        int out=-1,ok=mode==0 || mode>=7;
        CHECK(Ov002_IsTargetStillThere(&t,idx,&out)==ok);
        CHECK(out==(int)(side+slot*256));
        CHECK(Ov002_IsTargetStillThere(&t,idx,NULL)==ok);
        seen+=2;
    }
    printf("%d target reads\n",seen);
    return 0;
}

#include "review_link_keys.inc"
#include "review_chain_rows.inc"
#include "review_attack_snapshot.inc"
int main(int argc,char **argv){
    CHECK(!presence());
    CHECK(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=3;
    CardData_Load(gSave.language);
    CHECK(!link_keys());
    CHECK(!chain_rows());
    CHECK(!attack_rows());
    Ov002Duel *d=&data_ov002_022cf16c;
    PcCommandQueue *q=&data_ov002_022ce950;
    memset(d,0,sizeof *d);
    for(int flags=0;flags<65536;flags++){
        PcTrigger t={.id=0x14be,.location=flags};
        *q=(PcCommandQueue){.active=1};
        CHECK(func_ov002_021f49d0(&t)==1);
        CHECK(q->count==(((flags>>6)&63)!=35));
        if(q->count){
            PcCommand c=q->entries[0];
            CHECK(c.number==(0x25|(((flags^(flags>>14))&1)<<15)));
            CHECK(c.kind==100 && c.id==2 && !c.flags);
        }
    }
    for(int side=0;side<2;side++)
    for(int slot=0;slot<10;slot++)
    for(int owner=0;owner<2;owner++)
    for(int active=0;active<2;active++){
        memset(d,0,sizeof *d);
        *q=(PcCommandQueue){.active=1};
        PcTrigger t={.id=4507,.side=owner,.slot=3};
        d->players[side].slots[slot].card.id=4507;
        CHECK(func_ov002_021d5a08(&t,side,slot,0xfedc,0x1ab,0xcdef)==1);
        CHECK(q->count==1);
        PcCommand c=q->entries[0];
        CHECK(c.number==((side<<15)|54) && c.kind==(slot|0xab00));
        CHECK(c.id==0xfedc && c.flags==0xcdef);
        CHECK(Ov002_TryChangePosition(&t,side,slot,active,0)==(slot<5));
        if(slot<5){
            CHECK(q->count>=2);
            c=q->entries[1];
            CHECK(c.number==((side<<15)|52) && c.kind==slot && c.id==active && !c.flags);
        }else CHECK(q->count==1);
    }
    /* Spell immunity 3, immunity only against the opponent, trap
     * immunity. A monster in the back row uses the spell test. */
    const int targets[]={0x164e,0x1814,0x1437};
    for(int k=0;k<3;k++)
    for(int side=0;side<2;side++)
    for(int owner=0;owner<2;owner++)
    for(int slot=0;slot<5;slot++){
        memset(d,0,sizeof *d);
        *q=(PcCommandQueue){.active=1};
        PcTrigger t={.id=k==2?0x13f9:4507,.side=owner,.slot=5};
        Ov002Slot *target=&d->players[side].slots[slot];
        target->card.id=targets[k];
        target->active=1;
        int allow=k==1 && owner==side;
        CHECK(func_ov002_021d5a08(&t,side,slot,1,2,3)==allow);
        CHECK(Ov002_TryChangePosition(&t,side,slot,0,0)==allow);
        if(allow) CHECK(q->count>=2);
        else CHECK(!q->count);
    }
    puts("60 immunity pairs");
    CardData_Free();
    puts("65536 cost flags, 80 modifier and position pairs");
}
