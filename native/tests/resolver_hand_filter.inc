#include "request/request.h"
#include "battle/target.h"

static int check_hand_filter(PcTrigger *t, PcTrigger *prev) {
    Ov002Duel *d = &data_ov002_022cf16c;
    PcCommandQueue *q = &data_ov002_022ce950;
    unsigned id = t->id, side = t->side;
    Ov002Player *p = &d->players[side];
    int controller = data_ov002_022cd744[side];
    data_ov002_022cd744[side] = 0;
    if (id == 0x1476 || id == 0x198d || id == 0x1847) {
        p->handCount = 2;
        p->hand[0] = (Ov002CardWord){.id = 5019, .index = 4, .player = side};
        p->hand[1] = (Ov002CardWord){.id = 0x1121, .index = 5, .player = side};
    }
    if (id == 0x14e2) {
        t->value = 2;
        p->deckCount = 2;
    }
    if (id == 0x12dc) p->slots[2] = (Ov002Slot){.active = 1,
        .card = {.id = 5019, .index = 4, .player = side}};
    LegacyEvents *events = &data_ov002_022ce288;
    int state = pc_resolve_effect(t, prev);
    int expected = id == 0x15dd ? 100 :
        id == 0x1476 || id == 0x198d || id == 0x1908 || id == 0x14e2 ||
        id == 0x17a7 || id == 0x12dc || id == 0x1969 ? 127 : 0;
    REQUIRE(state == expected);
    if (id == 0x1476 || id == 0x198d) {
        TargetFilter fn = pc_battle_target_filter(7, 0x022107b4);
        REQUIRE(fn && pc_request_reference(fn) == 0x022107b4);
        REQUIRE(fn(side,11,0) == (id == 0x1476 ? 0 : 0x800));
        REQUIRE(fn(side,11,1) == 0x800 && !fn(1-side,11,1) && !fn(side,13,1));
        PcTrigger *copy = t + 1;
        *copy = (PcTrigger){.id = 0x183e, .side = 1-side, .flag14 = 1};
        REQUIRE(pc_swap_list_owner(copy) == t);
        REQUIRE(fn(side,11,1) == 0x800 && !fn(1-side,11,1));
        REQUIRE(pc_swap_list_owner(t) == copy);
        events->result = state;
        REQUIRE(pc_resolve_effect(t, prev) == 126);
        events->result = 126;
        if (id == 0x1476) {
            REQUIRE(pc_resolve_effect(t, prev) == 125);
            events->result = 125;
        }
        REQUIRE(d->selectionKind == 7 && d->selectionFilter == 0x022107b4);
        func_ov002_02259774(side, 11, 1, 11);
        REQUIRE(d->selectedId == 0x1121);
        if (id == 0x1476) {
            REQUIRE(pc_resolve_effect(t, prev) == 100);
            REQUIRE(data_ov002_022cd300.card == 0x1121 && data_ov002_022cd300.index == 10 + side);
            REQUIRE(data_ov002_022cd300.player == side && data_ov002_022cd300.savedCard == id);
            events->result = 100;
            REQUIRE(!pc_resolve_effect(t, prev));
            int old_cpu = data_ov002_022cd524;
            data_ov002_022cd744[side] = 1;
            d->selectionDone = 0;
            events->result = 126;
            REQUIRE(pc_resolve_effect(t, prev) == 125);
            REQUIRE(d->selectionDone && d->selectedPlayer == (int)side && d->selectedIndex == 1);
            REQUIRE(d->selectedAction == 11 && d->selectedId == 0x1121);
            data_ov002_022cd524 = old_cpu;
        } else {
            REQUIRE(pc_resolve_effect(t, prev) == 127);
            REQUIRE(events->target == 1 && q->count == 1);
            REQUIRE(q->entries[0].number == 0x3f && q->entries[0].id == (0x1a | side));
            REQUIRE(q->entries[0].kind == ((10 + side) << 6 | 0x16 | side));
        }
    } else if (id == 0x14e2 || id == 0x1a1f) {
        REQUIRE(q->count == 1 && q->entries[0].number == (0x55 | side << 15));
        if (id == 0x14e2) {
            events->result = state;
            REQUIRE(pc_resolve_effect(t, prev) == 127 && q->count == 2);
            REQUIRE(!pc_resolve_effect(t, prev) && events->target == 0);
        }
    } else if (id == 0x14f0) {
        REQUIRE(q->count == 3 && q->entries[0].number == 0x5b);
        REQUIRE(q->entries[1].number == (0x54 | side << 15));
        REQUIRE(q->entries[2].number == (0x54 | (1-side) << 15));
    } else if (id == 0x17a7) {
        events->result = state;
        REQUIRE(pc_resolve_effect(t, prev) == 100);
        events->result = 100;
        REQUIRE(!pc_resolve_effect(t, prev));
        REQUIRE(q->count == 1 && q->entries[0].number == (0x54 | side << 15));
    } else if (id == 0x12dc) {
        events->result = state;
        d->replyValues[0] = 0x200 | side;
        REQUIRE(!pc_resolve_effect(t, prev));
        REQUIRE(q->count == 2 && q->entries[0].number == (0x46 | side << 15));
        REQUIRE(q->entries[1].number == (0x25 | (1-side) << 15) && q->entries[1].kind == 750);
    } else {
        REQUIRE(!q->count && !d->leavingSlots);
    }
    data_ov002_022cd744[side] = controller;
    return 0;
}
