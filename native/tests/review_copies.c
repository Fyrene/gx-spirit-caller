/* List and location consumers, populated through independent EUR offsets. */
#include "list_owner.h"
#include "command_queue.h"
#include "card_list_storage.h"
#include "game/ov002_battle.h"
#include "game/ov002_selection.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

extern PcCommandQueue gOv002_CommandQueue;
#include "state/departure.h"
extern void Ov002_SelectListCardByOrder(int);
extern Ov002CardWord *Ov002_GetListCardByOrder(int);
extern int Ov002_AiFindUnselectedCardByOwnerAndId(u32,u32),Ov002_AiFindUnselectedCardById(int);
extern int Ov002_AiPickElementalHeroPartner(int),Ov002_AiFindMissingCardWithLimitBelowTwo(int),Ov002_AiFindMissingPriorityOrLimitedCard(int);
extern u32 Ov002_FindCard(u32);
extern int Card_GetDeckLimit(int);
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
static void put(void *dst,u32 word) { memcpy(dst,&word,4); }
static Ov002CardWord *cards=gOv002_CardListCards;
static u16 *tags=gOv002_CardListAreas;

static int lists(int limited) {
    PcListState *list=&gOv002_CardList;
    CHECK((uintptr_t)cards-(uintptr_t)list==0x10);
    CHECK((uintptr_t)tags-(uintptr_t)list==0x410);
    CHECK(!((uintptr_t)cards%8) && !((uintptr_t)tags%8));
    for (int i=0;i<256;i++) {
        tags[i]=(i<<8)|(255-i);
        put(&cards[i],0xc0000000u|((unsigned)i<<22)|((i&1)<<13)|(4200+i));
    }
    for (int i=0;i<256;i++) {
        list->count=i;
        Ov002_SelectListCardByOrder(i);
        CHECK(list->index==-1 && Ov002_GetListCardByOrder(i)==cards+i);
        list->count++;
        Ov002_SelectListCardByOrder(i);
        CHECK(list->index==i);
        if (i<255) CHECK(Ov002_GetListCardByOrder(i)==cards+i);
        CHECK(Ov002_AiFindUnselectedCardById(4200+i)==(i?-1:0));
        tags[i]&=255;
        CHECK(Ov002_AiFindUnselectedCardById(4200+i)==i);
        CHECK(Ov002_AiFindUnselectedCardByOwnerAndId(i&1,4200+i)==i);
        CHECK(Ov002_AiFindUnselectedCardByOwnerAndId(1-(i&1),4200+i)==-1);
        tags[i]|=i<<8;
    }
    for (int side=0;side<2;side++) for (int i=0;i<256;i++) {
        Ov002Player *p=&gOv002_Duel.players[side];
        memset(tags,0xff,512);
        tags[i]=0x23;
        list->count=256;
        put(&cards[i],limited|(side<<13));
        CHECK(Ov002_AiFindMissingCardWithLimitBelowTwo(side)==i && Ov002_AiFindMissingPriorityOrLimitedCard(side)==i);
        p->handCount=1;
        p->hand[0].id=limited;
        CHECK(Ov002_AiFindMissingCardWithLimitBelowTwo(side)==-1 && Ov002_AiFindMissingPriorityOrLimitedCard(side)==-1);
        p->hand[0].id=0x18a7;
        cards[i].id=0x18a6;
        CHECK(Ov002_AiPickElementalHeroPartner(side)==i);
        tags[i]|=0x100;
        CHECK(Ov002_AiPickElementalHeroPartner(side)==-1);
        p->handCount=0;
    }
    return 0;
}
static int locations(void) {
    const unsigned counts[]={80,30,80,110,110};
    const unsigned offsets[]={0x120,0x3a0,0x260,0x418,0x5d0};
    const unsigned sizes[]={12,24,16,20,28};
    Ov002Duel *d=&gOv002_Duel;
    for (unsigned side=0;side<2;side++) for (unsigned owner=0;owner<2;owner++) {
        unsigned key=234+owner, word=4507|(owner<<13)|(117u<<22);
        memset(d,0,sizeof *d);
        unsigned char *p=(unsigned char *)d+side*0x868;
        CHECK(Ov002_FindCard(key)==0x1000);
        for (unsigned i=0;i<11;i++) {
            put(p+0x30+20*i,word);
            CHECK(Ov002_FindCard(key)==(side|(i<<8)));
            put(p+0x30+20*i,0);
        }
        for (unsigned z=0;z<5;z++) for (unsigned i=0;i<counts[z];i++) {
            unsigned char *dest=p+offsets[z]+4*i;
            put(dest,word);
            put(p+sizes[z],i);
            CHECK(Ov002_FindCard(key)==0x1000);
            put(p+sizes[z],i+1);
            CHECK(Ov002_FindCard(key)==(side|((z+11)<<8)|(i<<16)));
            put(dest,0);
        }
        gOv002_Battle=(Ov002Battle){.player=1,.other=0,.slot=2,.otherSlot=4};
        put(&gOv002_SavedBattleSlots[side],word);
        CHECK(Ov002_FindCard(key)==(side?0xffff0400u:0xffff0201u));
        put(&gOv002_SavedBattleSlots[side],0);
    }
    return 0;
}
static int jar(void) {
    for (unsigned side=0;side<2;side++) for (unsigned i=0;i<128;i++) {
        memset(&gOv002_Duel,0,sizeof gOv002_Duel);
        LegacyEvents *e=&gOv002_Chain;
        memset(e,0,sizeof *e);
        e->result=0x7d;
        gOv002_CommandQueue=(PcCommandQueue){.active=1};
        Ov002Selection *s=&gOv002_Selection;
        memset(s,0,sizeof *s);
        PcTrigger *t=&e->entries[32];
        *t=(PcTrigger){.id=0x1331,.mode=1,.side=1-side};
        put(cards,4507|(side<<13)|(i<<22)|0xc0004000u);
        put(cards+1,4507|((1-side)<<13));
        CHECK(pc_resolve_effect(t,NULL)==0x7a);
        CHECK(s->player==side && s->card==4507 && s->index==2*i+side);
        CHECK(s->slot<5 && s->mode==2 && t->target_slots[side]==(1u<<s->slot));
        CHECK(!t->target_slots[1-side]);
    }
    return 0;
}
int main(int argc,char **argv) {
    CHECK(argc==2 && card_open_eur(argv[1]));
    DuelCardTables table={0};
    pc_bind_card_tables(&table);
    gSave.language=3;
    CardData_Load(gSave.language);
    int limited=0;
    for (int i=1;i<1460;i++) {
        int id=table.properties[i][0]&8191;
        if (id && Card_GetDeckLimit(id)==1) { limited=id; break; }
    }
    CHECK(limited && !lists(limited) && !locations() && !jar());
    CardData_Free();
    printf("EUR copy locations, 256 list positions, limited=%d, 256 Cyber Jar selections\n",limited);
    return 0;
}
