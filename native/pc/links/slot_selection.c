#include "slot_selection.h"
#include "effects/effects.h"
#include "list_owner.h"
#include "target_filter.h"

#include "resolve/adapter.h"
extern int Ov002_CountListableCards(int, int, int);
extern int data_ov002_022cd744[];
extern u16 Ov002_GetTargetSlot(void *, int);
extern int func_ov002_021e7584(void *, int, int);
extern int func_ov002_021ea2b4(void *, int, int);
extern PcFit func_ov002_02244b08;
extern PcFit func_ov002_021f6940;
extern PcFit func_ov002_021f82b8;
extern PcFit func_ov002_022423dc;
extern PcFit func_ov002_022410f0;
extern PcFit func_ov002_02240ee4;
extern PcFit func_ov002_02240efc;
extern PcFit func_ov002_02240f44;
extern PcFit func_ov002_02240a10;
extern PcFit func_ov002_022420ec;
extern PcFit func_ov002_02243508;
extern PcFit func_ov002_02243d28;
extern PcFit func_ov002_0223fd74, func_ov002_02244cd8;
extern PcFit func_ov002_02244e24, func_ov002_021fa0ec, func_ov002_021e8a18;
extern int func_ov002_02210bf0(void *, int, int);

/* Only the EUR identifier belongs in the packed duel. The filter
 * and its current chain owner are both native pointers. */
static const struct { int reference; PcFit *filter; } bindings[] = {
    {0x021f82b8, func_ov002_021f82b8},
    {0x022423dc, func_ov002_022423dc},
    {0x022410f0, func_ov002_022410f0},
    {0x02240ee4, func_ov002_02240ee4},
    {0x02240efc, func_ov002_02240efc},
    {0x02240f44, func_ov002_02240f44},
    {0x02240a10, func_ov002_02240a10},
    {0x022420ec, func_ov002_022420ec},
    {0x02243508, func_ov002_02243508},
    {0x021f6940, func_ov002_021f6940},
    {0x02243d28, func_ov002_02243d28},
    {0x021f27b4, fit_func_ov002_021f27b4},
    {0x021f208c, fit_func_ov002_021f208c},
    {0x0223fd74, func_ov002_0223fd74},
    {0x021fa0ec, func_ov002_021fa0ec},
    {0x02244cd8, func_ov002_02244cd8},
    {0x02244e24, func_ov002_02244e24},
    {0x021e8a18, func_ov002_021e8a18},
    {0x022575c8, Ov002_EffectFitsSlot},
    {0x021ea390, fit_func_ov002_021ea390},
    {0x02244b08, func_ov002_02244b08},
    {0x0225764c, func_ov002_0225764c},
    {0x021e7584, func_ov002_021e7584},
    {0x021e961c, fit_func_ov002_021e961c},
    {0x021ebf40, fit_func_ov002_021ebf40},
    {0x021ef92c, fit_Ov002_FitsSlotMagicalDimension},
    {0x02210bf0, func_ov002_02210bf0},
    {0x021e96a0, fit_func_ov002_021e96a0},
    {0x021ebe88, fit_func_ov002_021ebe88},
    {0x021ea2b4, func_ov002_021ea2b4},
    {0x021e9e58, fit_func_ov002_021e9e58}
};

PcFit *pc_slot_filter(int reference) {
    for (unsigned i = 0; i < sizeof bindings / sizeof *bindings; ++i)
        if (reference == bindings[i].reference) return bindings[i].filter;
    pc_unknown_target_filter(8, reference);
}

static void select_slot(int kind, int player, int card, PcFit *filter) {
    if (data_ov002_022cd744[player] == 1) {
        func_ov002_0228fa1c(player, card, filter);
        return;
    }
    for (unsigned i = 0; i < sizeof bindings / sizeof *bindings; ++i) {
        if (bindings[i].filter != filter) continue;
        Ov002Duel *duel = &data_ov002_022cf16c;
        duel->selectionKind = kind;
        duel->selectionFilter = bindings[i].reference;
        duel->actionRunning = 0;
        duel->selectionDone = 0;
        duel->selectionPlayer = player;
        duel->selectionCard = card;
        return;
    }
    pc_unknown_target_filter(kind, 0);
}

void Ov002_StartSlotSelection(int player, int card, PcFit *filter) {
    select_slot(8, player, card, filter);
}

void func_ov002_022593a8(int player, int card, PcFit *filter) {
    select_slot(10, player, card, filter);
}

/* The Spy only examines the opponent and the hand area. The common
 * selection callback supplies an index even when no card test is needed. */
int func_ov002_02216530(int player, int area, int index) {
    (void)index;
    return player != pc_list_owner()->side && area == 11 ? 0x800 : 0;
}

/* The previous chain entry is the record preceding the owner, never
 * an integer address read from the serialized owner word. */
static PcTrigger *previous_owner(int allow_primary_tail) {
    PcTrigger *owner = pc_list_owner();
    PcTrigger *chain = &data_ov002_022ce288.entries[32];
    /* 0228dc90 subtracts one complete record even at the first link.
     * Entry 31 is inside the same array. Serial Spell needs a real link. */
    if (allow_primary_tail && owner == chain)
        return &data_ov002_022ce288.entries[31];
    for (unsigned i = 1; i < 16; ++i)
        if (owner == &chain[i]) return &chain[i - 1];
    return NULL;
}

int func_ov002_022107b4(int player, int area, int index) {
    PcTrigger *owner = pc_list_owner();
    if (player != (owner->side ^ owner->flag14) || area != 11) return 0;
    if (owner->id == 0x183e) {
        owner = previous_owner(0);
        if (!owner) pc_missing_link("Serial Spell hand filter");
    }
    return Ov002_CountListableCards(player, owner->id, index) ? 0x800 : 0;
}

int func_ov002_0228dc90(int player, int slot) {
    PcTrigger *previous = previous_owner(1);
    if (previous) {
        if (previous->side == player) return 0;
        for (int j = 0; j < previous->target_count; ++j) {
            unsigned target = Ov002_GetTargetSlot(previous, j);
            if ((target & 255) == (unsigned)player && target >> 8 == (unsigned)slot) return 1;
        }
    }
    return 0;
}
