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

extern PcCommandQueue data_ov002_022ce950;
extern Ov002Slot gOv002_SavedBattleSlots[2];
extern void func_ov002_021afffc(int);
extern Ov002CardWord *func_ov002_021b004c(int);
extern int func_ov002_0227edc4(u32,u32),func_ov002_0227e784(int);
extern int func_ov002_0227e9d4(int),func_ov002_0227e88c(int),func_ov002_0227e7e8(int);
extern u32 Ov002_FindCard(u32);
extern int Card_GetDeckLimit(int);
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
static void put(void *dst,u32 word) { memcpy(dst,&word,4); }
static Ov002CardWord *cards=data_ov002_022cdc88;
static u16 *tags=data_ov002_022ce088;

static int lists(int limited) {
    PcListState *list=&data_ov002_022cdc78;
    CHECK((uintptr_t)cards-(uintptr_t)list==0x10);
    CHECK((uintptr_t)tags-(uintptr_t)list==0x410);
    CHECK(!((uintptr_t)cards%8) && !((uintptr_t)tags%8));
    for (int i=0;i<256;i++) {
        tags[i]=(i<<8)|(255-i);
        put(&cards[i],0xc0000000u|((unsigned)i<<22)|((i&1)<<13)|(4200+i));
    }
    for (int i=0;i<256;i++) {
        list->count=i;
        func_ov002_021afffc(i);
        CHECK(list->index==-1 && func_ov002_021b004c(i)==cards+i);
        list->count++;
        func_ov002_021afffc(i);
        CHECK(list->index==i);
        if (i<255) CHECK(func_ov002_021b004c(i)==cards+i);
        CHECK(func_ov002_0227e784(4200+i)==(i?-1:0));
        tags[i]&=255;
        CHECK(func_ov002_0227e784(4200+i)==i);
        CHECK(func_ov002_0227edc4(i&1,4200+i)==i);
        CHECK(func_ov002_0227edc4(1-(i&1),4200+i)==-1);
        tags[i]|=i<<8;
    }
    for (int side=0;side<2;side++) for (int i=0;i<256;i++) {
        Ov002Player *p=&data_ov002_022cf16c.players[side];
        memset(tags,0xff,512);
        tags[i]=0x23;
        list->count=256;
        put(&cards[i],limited|(side<<13));
        CHECK(func_ov002_0227e88c(side)==i && func_ov002_0227e7e8(side)==i);
        p->handCount=1;
        p->hand[0].id=limited;
        CHECK(func_ov002_0227e88c(side)==-1 && func_ov002_0227e7e8(side)==-1);
        p->hand[0].id=0x18a7;
        cards[i].id=0x18a6;
        CHECK(func_ov002_0227e9d4(side)==i);
        tags[i]|=0x100;
        CHECK(func_ov002_0227e9d4(side)==-1);
        p->handCount=0;
    }
    return 0;
}
static int locations(void) {
    const unsigned counts[]={80,30,80,110,110};
    const unsigned offsets[]={0x120,0x3a0,0x260,0x418,0x5d0};
    const unsigned sizes[]={12,24,16,20,28};
    Ov002Duel *d=&data_ov002_022cf16c;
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
        memset(&data_ov002_022cf16c,0,sizeof data_ov002_022cf16c);
        LegacyEvents *e=&data_ov002_022ce288;
        memset(e,0,sizeof *e);
        e->result=0x7d;
        data_ov002_022ce950=(PcCommandQueue){.active=1};
        Ov002Selection *s=&data_ov002_022cd300;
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
