static int check_target_write(void) {
    Ov002Duel *d = &data_ov002_022cf16c;
    LegacyEvents *events = &data_ov002_022ce288;
    PcCommandQueue *q = &data_ov002_022ce950;
    for (unsigned side = 0; side < 2; ++side) {
        memset(d, 0, sizeof *d);
        *events = (LegacyEvents){.list_start = 127};
        *q = (PcCommandQueue){.active = 1};
        PcTrigger *t = &events->entries[32];
        t->value = 0x12345678;
        for (unsigned i = 0; i < 6; ++i) {
            unsigned copy = 2 * (i + 1) + (1 - side);
            d->players[side].slots[i].card = (Ov002CardWord){.id=5019,.index=i+1,.player=1-side};
            d->records[copy].count = i & 3;
            Ov002_AddTarget(t, side, i);
            REQUIRE(q->count == i + 1 && t->target_count == i + 1);
            PcCommand cmd = q->entries[i];
            REQUIRE(cmd.number == (0x29 | (side << 15)) && cmd.kind == i);
            REQUIRE(cmd.id == copy && cmd.flags == i + 1);
            if (i == 5) {
                REQUIRE(t->extra == 127 && t->target_base == 5);
                REQUIRE(t->value == 0x12345678);
                break;
            }
            int position;
            REQUIRE(Ov002_IsTargetStillThere(t, i, &position));
            REQUIRE((unsigned)position == (side | i << 8));
            d->records[copy].count ^= 1;
            REQUIRE(!Ov002_IsTargetStillThere(t, i, NULL));
        }
        PcTrigger *next = t + 1;
        next->id = 5019;
        for (unsigned i = 5; i < 8; ++i) func_ov002_0223dad0(t, 0x1230 + i);
        REQUIRE(t->target_base == 8 && t->target_count == 6 && t->extra == 0x1235);
        REQUIRE(t->value == 0x12371236 && next->id == 5019);
    }
    return 0;
}

#include "dialog_text.h"
#include "duel_card_tables.h"
#include "links/slot_selection.h"
#include "links/dispatch.h"
#include <nitro/g2.h>

static int check_pick_prompt(void) {
    Ov002Duel *d = &data_ov002_022cf16c;
    LegacyEvents *events = &data_ov002_022ce288;
    PcCommandQueue *q = &data_ov002_022ce950;
    PcMenu *menu = pc_menu_state();
    int controllers[2] = {data_ov002_022cd744[0], data_ov002_022cd744[1]};
    data_ov002_022cd744[0] = data_ov002_022cd744[1] = 0;
    for (unsigned side = 0; side < 2; ++side) {
        unsigned other = 1 - side;
        memset(d, 0, sizeof *d);
        *events = (LegacyEvents){0};
        *q = (PcCommandQueue){.active=1};
        PcTrigger *t = &events->entries[32];
        *t = (PcTrigger){.id=0x13e9,.side=side,.slot=6,.mode=2};
        PcTrigger *old = pc_swap_list_owner(t);
        REQUIRE(pc_chain_dispatch(t, NULL, 1) == 1 && !d->selectionKind);
        Ov002Slot *slot = &d->players[other].slots[2];
        slot->card = (Ov002CardWord){.id=5019,.index=3,.player=other};
        slot->active = 1;
        REQUIRE(!pc_chain_dispatch(t, NULL, 1));
        REQUIRE(d->selectionKind == 8 && d->selectionFilter == 0x022575c8);
        REQUIRE(pc_slot_filter(d->selectionFilter) == Ov002_EffectFitsSlot);
        REQUIRE(menu->active && menu->mode == 0 && events->second_result == 1);
        /* Compare rendered tiles with a separate expansion of the EUR
         * template. This is a local formatting test, not a DS capture. */
        const char *fmt = DialogText_Get(0x45);
        const char *at = strstr(fmt, "%s");
        REQUIRE(at);
        char expected[256];
        int len = snprintf(expected, sizeof expected, "%.*s%s%s", (int)(at - fmt),
                           fmt, Card_GetName(0x13ea), at + 2);
        REQUIRE(len > 0 && (size_t)len < sizeof expected);
        unsigned char tiles[0x7500];
        unsigned char *base = G2S_GetBG2CharPtr();
        memcpy(tiles, base + 64, sizeof tiles);
        func_ov002_022a0e60(menu, (uintptr_t)expected);
        REQUIRE(!memcmp(tiles, base + 64, sizeof tiles));
        d->selectionDone = 1;
        d->selectedAction = 0;
        REQUIRE(!pc_chain_dispatch(t, NULL, 1) && !events->second_result && !q->count);
        REQUIRE(!pc_chain_dispatch(t, NULL, 1) && !d->selectionDone);
        d->selectionDone = 1;
        d->selectedAction = 11;
        d->selectedPlayer = other;
        d->selectedArea = 0;
        d->selectedIndex = 2;
        REQUIRE(pc_chain_dispatch(t, NULL, 1) == 1);
        REQUIRE(Ov002_IsTargetStillThere(t, 0, NULL) && q->count == 1);
        d->records[6+other].count = 1;
        func_ov002_0223de04(t, other, 2, 6+other);
        REQUIRE(t->target_slots[1] == t->target_slots[0]);
        REQUIRE(!Ov002_IsTargetStillThere(t, 1, NULL) && q->count == 2);
        REQUIRE(q->entries[1].flags == 2 && q->entries[1].id == 6 + other);
        /* Same field via the AI branch, two cards sharing this choice. */
        data_ov002_022cd744[side] = 1;
        for (unsigned id = 0x13e3; id <= 0x13e9; id += 6) {
            *t = (PcTrigger){.id=id,.side=side,.slot=6,.mode=2};
            *q = (PcCommandQueue){.active=1};
            d->selectionKind = 0;
            events->second_result = 0;
            REQUIRE(pc_chain_dispatch(t, NULL, 1) == 1);
            REQUIRE(!d->selectionKind && t->target_count == 1 && q->count == 1);
            int position;
            REQUIRE(Ov002_IsTargetStillThere(t, 0, &position));
            REQUIRE((unsigned)position == (other | 0x200));
        }
        data_ov002_022cd744[side] = 0;
        pc_swap_list_owner(old);
    }
    data_ov002_022cd744[0] = controllers[0];
    data_ov002_022cd744[1] = controllers[1];
    return 0;
}
