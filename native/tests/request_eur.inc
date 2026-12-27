#include "request/request.h"
#include "battle/target.h"
#include "command_queue.h"
extern PcCommandQueue data_ov002_022ce950;
extern int data_ov002_022cd744[];
extern int func_ov002_0227e784(int);
extern int func_ov002_0227edc4(u32, u32);
extern Ov002CardWord *func_ov002_021b004c(int);
extern char *Card_GetTypeName(int);
extern char *Card_GetAttributeName(int);

extern int func_ov002_0227f03c(int, int, int);
/* The serialized request carries the EUR filter ID, not a host address. */
extern int func_ov002_022107b4(int,int,int);
extern int func_ov002_02213654(int,int,int);
extern int func_ov002_02216530(int,int,int);
extern int func_ov002_0222ca78(int,int,int);
static int check_filter_references(void) {
    const int ids[]={0x022107b4,0x02213654,0x02216530,0x0222ca78};
    const TargetFilter callbacks[]={func_ov002_022107b4,func_ov002_02213654,
                                    func_ov002_02216530,func_ov002_0222ca78};
    for (unsigned i=0;i<4;i++) {
        REQUIRE(pc_request_filter(7,ids[i])==callbacks[i]);
        REQUIRE(pc_request_reference(callbacks[i])==ids[i]);
        REQUIRE(!pc_request_filter(9,ids[i]) && !pc_request_filter(7,ids[i]+1));
    }
    LegacyEvents old=data_ov002_022ce288;
    Ov002Duel *d=&data_ov002_022cf16c, saved=*d;
    PcTrigger *t=&data_ov002_022ce288.entries[33];
    PcTrigger *outer=pc_swap_list_owner(t);
    memset(d,0,sizeof *d);
    unsigned n=0;
    for (int owner=0;owner<2;owner++)
    for (int player=0;player<2;player++)
    for (int area=0;area<=15;area++)
    for (int index=0;index<2;index++)
    for (int flags=0;flags<4;flags++) {
        *t=(PcTrigger){.id=0x1764,.side=owner};
        Ov002Player *p=&d->players[player];
        if (area+index<=10) {
            Ov002Slot *slot=&p->slots[area+index];
            slot->card.id=(flags&1) ? 5019 : 0;
            slot->flags=(flags&2) ? 4 : 0;
        }
        REQUIRE(!callbacks[1](player,area,index));
        int hand=player!=owner && area==11;
        REQUIRE(callbacks[2](player,area,index)==(hand ? 0x800 : 0));
        if (area+index<=10 || area>=11) {
            int field=player!=owner && area<=10 && flags==1;
            REQUIRE(callbacks[3](player,area,index)==(hand || field ? 0x800 : 0));
        }
        p->handCount=2;
        p->hand[0].id=5019;
        p->hand[1].id=0x1121;
        t[-1]=(PcTrigger){.id=0x198d,.side=owner};
        t->id=flags&1 ? 0x183e : 0x198d;
        t->flag14=flags>>1;
        REQUIRE(callbacks[0](player,area,index)==
                (area==11 && player==(owner^(flags>>1)) ? 0x800 : 0));
        REQUIRE(pc_list_owner()==t);
        ++n;
    }
    pc_swap_list_owner(outer);
    data_ov002_022ce288=old;
    *d=saved;
    printf("EUR target references: %u configurations\n",n);
    return 0;
}
static int check_requests(void) {
    REQUIRE(!check_filter_references());
    Ov002Duel *d = &data_ov002_022cf16c;
    PcCommandQueue *q = &data_ov002_022ce950;
    PcCommandQueue saved = *q;
    PcListState old = data_ov002_022cdc78;
    REQUIRE(!*Card_GetTypeName(0) && !*Card_GetAttributeName(0));
    char buf[256], pair[256];
    pc_request_number(buf, "%d / %d", 2);
    pc_request_number(pair, buf, 5);
    REQUIRE(!strcmp(pair, "2 / 5"));
    for (int side = 0; side < 2; side++) {
        memset(d, 0, sizeof *d);
        int controller = data_ov002_022cd744[side];
        data_ov002_022cd744[side] = 1;
        d->requestPlayer = side;
        TargetFilter f = pc_battle_target_filter(7, 0x0226bad0);
        REQUIRE(pc_request_reference(f) == 0x0226bad0);
        REQUIRE(!pc_request_filter(9, 0x0226bad0));
        REQUIRE(f(1 - side, 11, 0) == 0x800 && !f(side, 11, 0) && !f(1 - side, 0, 0));
        REQUIRE(pc_battle_target_filter(9, 0x0226b2b8) == func_ov002_0226b2b8);
        data_ov002_022cd744[side] = controller;
        data_ov002_022cdc78.count = 2;
        data_ov002_022cdc88[0] = (Ov002CardWord){.id = 4007, .player = side};
        data_ov002_022cdc88[1] = (Ov002CardWord){.id = 4007, .player = 1 - side};
        func_ov002_021aff4c(0, 1);
        func_ov002_021aff4c(1, 0);
        REQUIRE(func_ov002_021b004c(1) == data_ov002_022cdc88);
        REQUIRE(func_ov002_0227e784(4007) == 1 && func_ov002_0227edc4(side, 4007) == -1);
        REQUIRE(func_ov002_0227edc4(1 - side, 4007) == 1);
        REQUIRE(func_ov002_0227f03c(side, 0, 0) == 1);
        func_ov002_021aff4c(1, 1);
        REQUIRE(func_ov002_0227f03c(side, 0, 0) == -1);
        func_ov002_021aff4c(0, 0);
        func_ov002_021aff4c(1, 0);
        for (int discard = 0; discard <= 1; discard++) {
            memset(q, 0, sizeof *q);
            memset(d, 0, sizeof *d);
            Ov002Player *player = &d->players[side];
            REQUIRE(func_ov002_0226b73c(side, 0, 1, discard) == 1);
            REQUIRE(!q->count && !d->requestState && !d->randomSeed);
            player->handCount = 1;
            player->hand[0] = (Ov002CardWord){.id = 4007, .index = 3, .player = side};
            REQUIRE(!func_ov002_0226b73c(side, 0, 1, discard) && d->requestState == 1);
            REQUIRE(!func_ov002_0226b73c(side, 0, 1, discard));
            REQUIRE(d->randomSeed == 0x269ec3 && d->replyValues[0] == 6 + side && !d->replyValues[1]);
            REQUIRE(q->count >= 3 && q->entries[0].number == (0x53 | (side << 15)));
            REQUIRE(q->entries[1].number == (41 | (side << 15)) && q->entries[1].kind == 11 &&
                    q->entries[1].id == 6 + side);
            REQUIRE(!func_ov002_0226b73c(side, 0, 1, discard) && d->requestState == 2);
            REQUIRE(func_ov002_0226b73c(side, 0, 1, discard) == 1 && d->randomSeed == 0x269ec3);
        }
    }
    *q = saved;
    data_ov002_022cdc78 = old;
    puts("EUR request filters, AI list exclusions, hand commands and RNG for both players OK");
    return 0;
}
