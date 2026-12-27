#include "links/trigger_actions.h"

static int check_effect_actions(void) {
    PcCommandQueue *q = &data_ov002_022ce950;
    Ov002Duel *duel = &data_ov002_022cf16c;
    for (int side = 0; side < 2; ++side) {
        memset(duel, 0, sizeof *duel);
        memset(&data_ov002_022ce288, 0, sizeof data_ov002_022ce288);
        *q = (PcCommandQueue){.active = 1};
        duel->turnPlayer = side;
        int owner = side << 15, other = (1 - side) << 15;
        Ov002Slot *slot = &duel->players[side].slots[2];
        Ov002Slot *field = &duel->players[1 - side].slots[10];
        *slot = (Ov002Slot){.card = {.id = 0x1817, .player = side}, .active = 1, .counter = 3};
        *field = (Ov002Slot){.card = {.id = 0x1a0c}, .active = 1, .counter = 2};
        PcTrigger self = {.id = 0x1af6, .side = side, .flag14 = 1};
        REQUIRE(pc_chain_dispatch(&self, NULL, 0));
        REQUIRE(q->count == 1 && q->entries[0].number == (other | 0x25) &&
                q->entries[0].kind == 500 && q->entries[0].id == 2);
        REQUIRE(!pc_resolve_effect(&self, NULL));
        REQUIRE(q->count == 3 && q->entries[1].number == (owner | 0x3c) &&
                q->entries[1].kind == 2 && q->entries[1].id == (u16)-3 && !q->entries[1].flags);
        REQUIRE(q->entries[2].number == (other | 0x3c) && q->entries[2].kind == 10 &&
                q->entries[2].id == (u16)-2 && q->entries[2].flags == 1);
        self.id = 0x1b29;
        REQUIRE(!pc_resolve_effect(&self, NULL));
        REQUIRE(q->count == 4 && q->entries[3].number == (other | 0x3c) &&
                q->entries[3].kind == 10 && q->entries[3].id == 2 && q->entries[3].flags == 1);
        self = (PcTrigger){.id = 0x1618, .side = side};
        REQUIRE(!pc_resolve_effect(&self, NULL) && q->count == 4);
        self.mode = 1;
        REQUIRE(!pc_resolve_effect(&self, NULL));
        REQUIRE(q->count == 5 && q->entries[4].number == (owner | 0x3c) &&
                q->entries[4].kind == 2 && q->entries[4].id == 1 && !q->entries[4].flags);
        REQUIRE(slot->counter == 3 && field->counter == 2);

        *q = (PcCommandQueue){.active = 1};
        *field = (Ov002Slot){0};
        *slot = (Ov002Slot){.card = {.id = 0x18a6, .index = 3, .player = side}, .active = 1};
        self = (PcTrigger){.id = 0x195b, .side = side, .target_count = 1};
        self.target_slots[0] = side | (2 << 1) | ((6 + side) << 5);
        ++slot->card.index;
        REQUIRE(!pc_resolve_effect(&self, NULL) && !q->count);
        --slot->card.index;
        REQUIRE(!pc_resolve_effect(&self, NULL));
        REQUIRE(q->count && q->entries[0].number == (owner | 0x36) &&
                q->entries[0].kind == 0x202 && q->entries[0].id == 0x195b && q->entries[0].flags == 1);

        *q = (PcCommandQueue){.active = 1};
        self = (PcTrigger){.id = 0x1389, .side = side};
        REQUIRE(!pc_resolve_effect(&self, NULL) && !q->count);
        self.side = 1 - side;
        REQUIRE(!pc_resolve_effect(&self, NULL));
        REQUIRE(q->count && q->entries[0].number == (owner | 0x34) &&
                q->entries[0].kind == 2 && !q->entries[0].id);
    }
    static const u16 spells[] = {0x10f6, 0x10f7, 0x14f5, 0x1a0e};
    for (int side = 0; side < 2; ++side) {
        for (unsigned n = 0; n < sizeof spells / sizeof spells[0]; ++n) {
            memset(duel, 0, sizeof *duel);
            memset(&data_ov002_022ce288, 0, sizeof data_ov002_022ce288);
            *q = (PcCommandQueue){.active = 1};
            duel->turnPlayer = side;
            PcTrigger *self = &data_ov002_022ce288.entries[32];
            *self = (PcTrigger){.id = spells[n], .side = side, .slot = 5};
            for (int p = 0; p < 2; p++)
                duel->players[p].slots[2] = (Ov002Slot){
                    .card = {.id = 5019, .index = 1, .player = p}, .active = 1};
            REQUIRE(!pc_resolve_effect(self, NULL));
            int both = n == 0 || n == 3;
            u32 mask = both ? 0x40004u : 4u << (16 * (1 - side));
            REQUIRE(duel->leavingSlots == mask);
            int damage = 0, departed = 0;
            for (unsigned i = 0; i < q->count; ++i) {
                PcCommand cmd = q->entries[i];
                if ((cmd.number & 0x7fff) == 0x31) {
                    REQUIRE(cmd.kind == 2 && (cmd.id & 255) == 14);
                    REQUIRE((cmd.number >> 15) == (both && !departed ? side : 1 - side));
                    ++departed;
                } else if ((cmd.number & 0x7fff) == 0x25) {
                    REQUIRE((cmd.number >> 15) == 1 - side && cmd.flags == self->id);
                    REQUIRE((n == 3 && !departed) || (n == 2 && departed == 1));
                    damage += cmd.kind;
                }
            }
            REQUIRE(departed == 1 + both);
            REQUIRE(damage == (n == 2 ? 1000 : n == 3 ? 300 : 0));
        }
        /* 1147 exists in the effect table, outside the playable EUR
         * collection. Exercise the two-target resolver by its table role. */
        memset(duel, 0, sizeof *duel);
        *q = (PcCommandQueue){.active = 1};
        PcTrigger *self = &data_ov002_022ce288.entries[32];
        *self = (PcTrigger){.id = 0x1147, .side = side, .mode = 1, .target_count = 2};
        for (int p = 0; p < 2; ++p) {
            duel->players[p].slots[1] = (Ov002Slot){
                .card = {.id = 0xfd6, .player = p, .index = 1}, .active = 1};
            self->target_slots[p] = p | (1 << 1) | ((2 + p) << 5);
        }
        ++duel->records[2 + side].count;
        REQUIRE(!pc_resolve_effect(self, NULL));
        REQUIRE(duel->leavingSlots == (2u << (16 * (1 - side))));
        *q = (PcCommandQueue){.active = 1};
        *self = (PcTrigger){.id = 0x1a0e, .side = side, .flag5 = 1};
        self[1] = (PcTrigger){.id = 0x156e, .side = 1 - side};
        REQUIRE(Ov002_DealEffectDamage(self, 1 - side, 300) && !self->flag5);
        REQUIRE(q->count && q->entries[0].number == (0x25 | (side << 15)));
        unsigned before = q->count;
        self->flag5 = 1;
        self[1].id = 0x198f;
        REQUIRE(!Ov002_DealEffectDamage(self, side, 300) && q->count == before);
    }
    for (int side = 0; side < 2; ++side) {
        for (int skull = 0; skull < 2; ++skull) {
            memset(duel, 0, sizeof *duel);
            memset(&data_ov002_022ce288, 0, sizeof data_ov002_022ce288);
            *q = (PcCommandQueue){.active = 1};
            PcTrigger dice = {.id = 4815 + skull, .side = side, .slot = 7};
            for (int p = 0; p < 2; ++p)
                duel->players[p].slots[2] = (Ov002Slot){
                    .card = {.id = 5019, .player = p}, .active = 1};
            data_ov002_022ce288.result = 0x80;
            REQUIRE(pc_resolve_effect(&dice, NULL) == 0x7f && !q->count);
            REQUIRE(duel->requestActive && duel->requestKind == 22 && duel->requestPlayer == side &&
                    duel->requestValues[0] == 7 && !duel->requestValues[1]);
            duel->requestActive = 0;
            duel->replyValues[0] = side ? 6 : 1;
            data_ov002_022ce288.result = 0x7f;
            REQUIRE(!pc_resolve_effect(&dice, NULL) && q->count == 1);
            REQUIRE(q->entries[0].number == (54 | ((side ^ skull) << 15)) &&
                    q->entries[0].kind == 0x202 && q->entries[0].id == dice.id &&
                    q->entries[0].flags == (side ? 600 : 100));
        }
    }
    int original_index=data_ov002_022cdc78.index;
    for (int side=0;side<2;++side) {
        memset(duel,0,sizeof *duel);
        memset(&data_ov002_022ce288,0,sizeof data_ov002_022ce288);
        *q=(PcCommandQueue){.active=1};
        PcTrigger *t=&data_ov002_022ce288.entries[32];
        *t=(PcTrigger){.id=0x15b6,.side=side,.mode=1,.flag2=1};
        data_ov002_022ce288.result=0x7f;
        data_ov002_022cdc78.index=8;
        REQUIRE(!pc_resolve_effect(t,NULL) && data_ov002_022cdc78.index==8);
        t->flag2=0;
        REQUIRE(pc_resolve_effect(t,NULL)==0x7c && !data_ov002_022cdc78.index && !q->count);
        *t=(PcTrigger){.id=0x10f0,.side=side,.slot=10,.copy=6+side};
        Ov002Slot *field=&duel->players[side].slots[10];
        field->card=(Ov002CardWord){.id=t->id,.player=side,.index=4};
        REQUIRE(!pc_resolve_effect(t,NULL) && !q->count);
        field->card.index=3;
        REQUIRE(!pc_resolve_effect(t,NULL) && q->count==1);
        REQUIRE(q->entries[0].number==0x14 && q->entries[0].kind==t->id && q->entries[0].id==1);
        for (int target=0;target<2;target++) {
            *q=(PcCommandQueue){.active=1};
            *t=(PcTrigger){.id=0x10f8,.side=side};
            t->target_slots[0]=target;
            REQUIRE(!pc_resolve_effect(t,NULL) && q->count);
            REQUIRE(q->entries[0].number==(0x24|(target<<15)) && q->entries[0].kind==200);
        }
        const int ids[]={0x11d8,0x1744,0x1720}, limits[]={5,2,1};
        Ov002Player *p=&duel->players[side^1];
        for (int i=0;i<3;i++)
        for (int n=0;n<=6;n++) {
            *q=(PcCommandQueue){.active=1};
            *t=(PcTrigger){.id=ids[i],.side=side,.mode=1};
            p->deckCount=n;
            for (int j=0;j<n;j++)
                p->deck[j]=(Ov002CardWord){.id=5019,.index=j+1,.player=side^1};
            REQUIRE(!pc_resolve_effect(t,NULL) && q->count);
            REQUIRE(q->entries[0].number==(0x56|((side^1)<<15)) &&
                    q->entries[0].kind==(n<limits[i] ? n : limits[i]) && q->entries[0].flags==1);
        }
    }
    data_ov002_022cdc78.index=original_index;
    puts("EUR dice: request, reply and modifier for both cards and sides OK");
    puts("EUR destruction: owner, opponent, order and conditional damage OK");
    puts("EUR effect commands: cost, three counter effects, replaced target and position on both sides OK");
    return 0;
}
