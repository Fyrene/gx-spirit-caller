#include "links/slot_selection.h"

static int check_ritual(PcTrigger *t, PcTrigger *prev) {
    Ov002Duel *d = &data_ov002_022cf16c;
    LegacyEvents *events = &data_ov002_022ce288;
    unsigned side = t->side;
    Ov002Player *p = &d->players[side];
    int controller = data_ov002_022cd744[side];
    data_ov002_022cd744[side] = 0;
    switch (t->id) {
    case 0x1245: {
        /* Fixed level-eight recipe, EUR record 1. */
        p->hand[0] = (Ov002CardWord){.id = 4366, .player = side, .index = 1};
        p->hand[1] = (Ov002CardWord){.id = 4007, .player = side, .index = 2};
        d->records[2 + side].id = 4366;
        d->records[4 + side].id = 4007;
        p->handCount = 1;
        REQUIRE(pc_resolve_effect(t, prev) == 0);
        p->handCount = 2;
        REQUIRE(pc_resolve_effect(t, prev) == 0x7e && t->ritual_index == 1);
        events->result = 0x7e;
        REQUIRE(pc_resolve_effect(t, prev) == 0x7d && events->ritual_remaining == 8);
        events->result = 0x7d;
        REQUIRE(pc_resolve_effect(t, prev) == 0x7c);
        REQUIRE(d->selectionKind == 9 && d->selectionFilter == 0x022477a0);
        TargetFilter fn = pc_battle_target_filter(9, d->selectionFilter);
        REQUIRE(fn && fn(side, 11, 1) == 0x800);
        events->result = 0x7c;
        REQUIRE(pc_resolve_effect(t, prev) == 0x7d && !t->ritual_count);
        events->result = 0x7d;
        REQUIRE(pc_resolve_effect(t, prev) == 0x7c);
        events->result = 0x7c;
        events->list_start = 127;
        d->selectionDone = 1;
        d->selectedAction = 11;
        d->selectedPlayer = side;
        d->selectedArea = 11;
        d->selectedIndex = 1;
        REQUIRE(pc_resolve_effect(t, prev) == 0x64);
        REQUIRE(t->ritual_count == 1 && events->list_ring[127] == 4 + side);
        REQUIRE(events->ritual_remaining == 0 && t->ritual_flags == (1u << side));
        events->result = 0x64;
        REQUIRE(pc_resolve_effect(t, prev) == 0x63 && data_ov002_022ce950.count);
        events->result = 0x63;
        REQUIRE(pc_resolve_effect(t, prev) == 0x62);
        REQUIRE(data_ov002_022cd300.card == 4366 && data_ov002_022cd300.index == 2 + side);
        REQUIRE(data_ov002_022cd300.player == side && data_ov002_022cd300.mode == 2);
        events->result = 0x62;
        REQUIRE(pc_resolve_effect(t, prev) == 0);
        break;
    }
    case 0x13ed: {
        p->handCount = 3;
        p->hand[0] = (Ov002CardWord){.id = 5019, .index = 4, .player = side};
        p->hand[1] = (Ov002CardWord){.id = 0x1244, .index = 5, .player = side};
        p->hand[2] = (Ov002CardWord){.id = 0x1245, .index = 6, .player = side};
        REQUIRE(pc_resolve_effect(t, prev) == 0x7f);
        for (int i = 0; i < 3; ++i) {
            REQUIRE(d->selectionKind == (i == 2 ? 9 : 7) && d->selectionFilter == 0x0221beac);
            TargetFilter fn = pc_battle_target_filter(d->selectionKind, d->selectionFilter);
            REQUIRE(fn && fn(side, 11, i) == 0x800);
            REQUIRE(!fn(1 - side, 11, i));
            if (i == 2) REQUIRE(!fn(side, 11, 1));
            d->selectionDone = 1;
            d->selectedAction = 11;
            d->selectedIndex = i;
            events->result = 0x7f - 2 * i;
            REQUIRE(pc_resolve_effect(t, prev) == 0x7e - 2 * i);
            REQUIRE(t->target_slots[i] == i);
            if (i == 2) break;
            --events->result;
            REQUIRE(pc_resolve_effect(t, prev) == 0x7d - 2 * i);
        }
        break;
    }
    case 0x1470:
        REQUIRE(pc_resolve_effect(t, prev) == 0x7f && prev->flag2);
        events->result = 0x7f;
        REQUIRE(pc_resolve_effect(t, prev) == 0);
        break;
    case 0x1678:
        REQUIRE(pc_resolve_effect(t, prev) == 0);
        events->result = 0x7f;
        REQUIRE(pc_resolve_effect(t, prev) == 0x7e);
        REQUIRE(d->selectionKind == 10 && d->selectionFilter == 0x021ef92c);
        REQUIRE(pc_slot_filter(d->selectionFilter) == fit_Ov002_FitsSlotMagicalDimension);
        break;
    case 0x0fb6:
        REQUIRE(pc_resolve_effect(t, prev) == 0x7f);
        events->result = 0x7f;
        d->dialogResult = 1;
        REQUIRE(pc_resolve_effect(t, prev) == 0x7e);
        events->result = 0x7e;
        d->replyValues[1] = 1;
        REQUIRE(pc_resolve_effect(t, prev) == 10);
        break;
    default: return 1;
    }
    data_ov002_022cd744[side] = controller;
    return 0;
}
