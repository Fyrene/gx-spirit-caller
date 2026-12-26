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
    puts("EUR effect commands: cost, three counter effects, replaced target and position on both sides OK");
    return 0;
}
