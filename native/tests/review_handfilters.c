/* Cross-check shared native owner and selection slots for four EUR filters. */
#include "list_owner.h"
#include "command_queue.h"
#include "request/request.h"
#include "trial/fusion.h"
#include "game/ov002_selection.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
extern PcCommandQueue data_ov002_022ce950;
extern int func_ov002_021ca440(int,int);
/* Compare the registered callback against the low nibble of EUR CARD_Prop.
 * Write the DS layout directly, with different neighbors and upper bits. */
static int spirit(const DuelCardTables *cards) {
    TargetFilter f=pc_request_filter(7,0x0226baf8);
    CHECK(f && cards->indices && cards->properties);
    Ov002Duel *d=&data_ov002_022cf16c;
    _Static_assert(sizeof *d==0x1dc0,"EUR state");
    unsigned char *raw=(void *)d;
    int hits=0;
    for (int side=0;side<2;side++) {
        memset(d,0,sizeof *d);
        d->players[side].handCount=80;
        for (int i=0;i<80;i++) {
            unsigned char *slot=raw+side*0x868+288+i*4;
            for (int id=4000;id<7040;id++) {
                unsigned k=cards->indices[id-4000];
                CHECK(k<1460);
                int allowed=(cards->properties[k][1]&15)==7;
                unsigned word=0xffffe000u|id;
                memcpy(slot,&word,4);
                int other=1-side;
                memcpy(raw+0x1d94,&other,4);
                CHECK(f(side,11,i)==allowed*0x800);
                CHECK(!f(side,10,i) && !f(side,12,i));
                memcpy(raw+0x1d94,&side,4);
                CHECK(!f(side,11,i));
                hits+=allowed;
            }
        }
    }
    CHECK(hits && hits<486400);
    printf("Spirit filter: 486400 words, %d accepted, own and adjacent areas excluded\n",hits);
    return 0;
}
static int hand(void) {
    TargetFilter own=pc_request_filter(7,0x0221292c);
    TargetFilter set=pc_request_filter(7,0x02229dcc);
    TargetFilter material=pc_request_filter(7,0x0223ba28);
    TargetFilter discard=pc_request_filter(7,0x0221beac);
    CHECK(own && set && material && discard && pc_request_filter(9,0x0221beac)==discard);
    const int ids[]={0x1531,0x161e,0x1656,0x1685,0x1686,4007};
    LegacyEvents *e=&data_ov002_022ce288;
    Ov002Duel *d=&data_ov002_022cf16c;
    PcTrigger *t=&e->entries[31];
    PcTrigger *previous=pc_swap_list_owner(t);
    for (int side=0;side<2;side++) {
        Ov002Player *p=&d->players[side];
        memset(d,0,sizeof *d);
        *t=(PcTrigger){.id=0x169e,.side=side};
        p->handCount=80;
        for (int i=0;i<80;i++) {
            CHECK(own(side,11,i)==0x800 && !own(1-side,11,i) && !own(side,10,i));
            for (int k=0;k<6;k++) {
                p->hand[i]=(Ov002CardWord){.id=ids[k],.player=1-side,.index=i,.unk30=3};
                for (int flags=0;flags<32;flags++) {
                    t->target_slots[0]=flags;
                    t->target_slots[1]=31-flags;
                    int result=k<5 && !(flags&(1<<k)) ? 0x800:0;
                    CHECK(set(side,11,i)==result && !set(side,10,i) && !set(1-side,11,i));
                }
                if (k==5) continue;
                t->target_slots[0]=0;
                e->result=0x7d;
                e->attempt=i;
                data_ov002_022ce950=(PcCommandQueue){.active=1};
                data_ov002_022cd300=(Ov002Selection){0};
                CHECK(pc_resolve_effect(t,NULL)==0x7f);
                CHECK(t->target_slots[0]==(1u<<k) && t->target_slots[1]==0);
                CHECK(!set(side,11,i) && data_ov002_022cd300.card==ids[k]);
            }
            t->target_count=3;
            t->target_base=0;
            p->hand[i].id=4007;
            CHECK(func_ov002_021ca440(side,4007) && discard(side,11,i)==0x800);
            p->hand[i].id=0x13f9;
            CHECK(!discard(side,11,i));
            t->target_base=1;
            CHECK(discard(side,11,i)==0x800 && !discard(1-side,11,i));
            t->target_base=2;
            t->target_slots[1]=i;
            CHECK(!discard(side,11,i));
            t->target_slots[1]=79-i;
            CHECK(discard(side,11,i)==0x800 && !discard(side,12,i));
        }
        pc_fusion_work=(PcFusionWork){.count=1};
        data_ov002_022ce93c[0]=4007;
        p->hand[79].id=4007;
        for (int reverse=0;reverse<2;reverse++) {
            t->flag14=reverse;
            t->side=side^reverse;
            CHECK(material(side,11,79)==0x800 && !material(1-side,11,79));
            CHECK(!material(side,12,79));
        }
    }
    CHECK(pc_swap_list_owner(previous)==t);
    return 0;
}
int main(int argc,char **argv) {
    CHECK(argc==2 && card_open_eur(argv[1]));
    DuelCardTables table={0};
    pc_bind_card_tables(&table);
    gSave.language=3;
    CardData_Load(gSave.language);
    CHECK(!spirit(&table));
    CHECK(!hand());
    CardData_Free();
    puts("Hand filters: 30720 flag combinations, 800 selections, four filter identities");
    return 0;
}
