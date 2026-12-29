#include "links/slot_selection.h"

extern int Ov002_GetSelectionActionMask(int, int, unsigned);
extern void Ov002_RecordSelectedAction(int, int, int, int);
extern int gOv002_PlayerTypes[];

/* Exercise both paths through the same filter. Only the die response
 * and the human's choice are provided here by the test. */
static int check_slot_picker(void) {
    static const struct { u16 id, mode; } cases[] = {
        {0x1738,1}, {0x1696,3}, {0x1878,3}, {0x1540,1}, {0x195e,0}, {0x14df,0}
    };
    Ov002Duel *d = &gOv002_Duel;
    LegacyEvents *events = &gOv002_Chain;
    PcCommandQueue *q = &gOv002_CommandQueue;
    int old_cpu = gOv002_AiState.player;
    PcTrigger *t = &events->entries[33], *prev = t - 1;
    PcTrigger *saved = pc_swap_list_owner(t);
    PcMenu *menu = pc_menu_state(), old_menu = *menu;
    for (unsigned side = 0; side < 2; ++side) {
        unsigned other = 1 - side;
        int controller = gOv002_PlayerTypes[side];
        for (unsigned i = 0; i < sizeof cases / sizeof *cases; ++i) {
            unsigned id = cases[i].id;
            for (int cpu = 0; cpu < 2; ++cpu) {
                memset(d, 0, sizeof *d);
                memset(events, 0, sizeof *events);
                *menu = old_menu;
                *q = (PcCommandQueue){.active = 1};
                d->turnPlayer = side;
                events->depth = 1;
                events->result = 128;
                gOv002_PlayerTypes[side] = cpu;
                *t = (PcTrigger){.id = id, .side = side, .slot = 5, .index = side + 6,
                                 .mode = cases[i].mode};
                *prev = (PcTrigger){.side = other, .target_count = 1};
                prev->target_slots[0] = side | 4;
                REQUIRE(Ov002_AiIsPreviousOpposingLinkTarget(side, 2) && !Ov002_AiIsPreviousOpposingLinkTarget(side, 1));
                REQUIRE(!Ov002_AiIsPreviousOpposingLinkTarget(other, 2));
                const PcEffect *e = Ov002_FindEffectRecord(t);
                REQUIRE(e && e->resolve != Resolve_None);
                int state = pc_resolve_effect(t, prev);
                if (i >= 3) {
                    REQUIRE(!state && !q->count);
                    continue;
                }
                REQUIRE(state == 127 && d->requestActive && d->requestPlayer == (int)side);
                REQUIRE(d->requestKind == (id == 0x1878 ? 21 : 22));
                d->players[other].slots[2] = (Ov002Slot){.active = 1,
                    .card = {.id = 5019, .player = other, .index = 4}};
                d->requestActive = 0;
                d->replyValues[0] = 5;
                d->replyValues[1] = 1;
                events->result = state;
                REQUIRE(pc_resolve_effect(t, prev) == 126);
                events->result = 126;
                REQUIRE(pc_resolve_effect(t, prev) == 125);
                if (!cpu) {
                    REQUIRE(d->selectionKind == 8 && d->selectionPlayer == (int)side);
                    REQUIRE(d->selectionCard == (int)id && !d->selectionDone);
                    REQUIRE(d->selectionFilter == (id == 0x1878 ? 0x021e961c : 0x021e96a0));
                    d->selectionActive = 1;
                    REQUIRE(!Ov002_GetSelectionActionMask(other, 1, 0) && d->unk1d80 == 9);
                    REQUIRE(Ov002_GetSelectionActionMask(other, 1, 1) == 0x800);
                    events->result = 125;
                    REQUIRE(pc_resolve_effect(t, prev) == 126 && !d->leavingSlots);
                    Ov002_RecordSelectedAction(other, 2, 0, 11);
                }
                REQUIRE(d->selectionDone && d->selectedPlayer == (int)other &&
                        d->selectedArea == 2 && d->selectedCopy == (int)(8 + other));
                events->result = 125;
                REQUIRE(pc_resolve_effect(t, prev) == (id == 0x1878 ? 124 : 0));
                REQUIRE(d->leavingSlots == (1u << (other * 16 + 2)));
                if (id == 0x1878) {
                    events->result = 124;
                    REQUIRE(!pc_resolve_effect(t, prev));
                }
            }
        }
        gOv002_PlayerTypes[side] = controller;
    }
    gOv002_AiState.player = old_cpu;
    pc_swap_list_owner(saved);
    puts("EUR slot selection: six callbacks, three human and CPU paths, both sides OK");
    return 0;
}
