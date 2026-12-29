#include "slot_selection.h"
#include "effects/effects.h"
#include "list_owner.h"
#include "target_filter.h"

#include "resolve/adapter.h"
extern int Ov002_CountListableCards(int, int, int);
extern int gOv002_PlayerTypes[];
extern u16 Ov002_GetTargetSlot(void *, int);
extern int Ov002_EffectFitsUnmarkedSlot(void *, int, int);
extern int Ov002_CanDestroyOtherFaceUpSpellTrap(void *, int, int);
extern PcFit Ov002_FitsUnusedOpponentSpellZone;
extern PcFit Ov002_IsOwnOccupiedMonsterSlot;
extern PcFit Ov002_IsOwnSpellCounterSource;
extern PcFit Ov002_FitsFreeZoneExceptLast;
extern PcFit Ov002_FitsNewEquipTarget;
extern PcFit Ov002_FitsAlternateMonsterTarget;
extern PcFit Ov002_FitsSameSideAlternateMonster;
extern PcFit Ov002_FitsAlternateSpellOrTrap;
extern PcFit Ov002_FitsTwoOwnThenOpponent;
extern PcFit Ov002_FitsOpponentThenOwnSlot;
extern PcFit Ov002_FitsTwoOpposingThenOwn;
extern PcFit Ov002_FitsUnusedOpponentMonsterZone;
extern PcFit Ov002_FitsUnchosenSlot, Ov002_FitsAdjacentFreeMonsterZone;
extern PcFit Ov002_FitsZoneBesideFirstTarget, Ov002_IsUnselectedStatTribute, fit_Ov002_FitsSlotEquipTarget;
extern int Ov002_FitsDarkMagicianTribute(void *, int, int);

/* Only the EUR identifier belongs in the packed duel. The filter
 * and its current chain owner are both native pointers. */
static const struct { int reference; PcFit *filter; } bindings[] = {
    {0x021f82b8, Ov002_IsOwnSpellCounterSource},
    {0x022423dc, Ov002_FitsFreeZoneExceptLast},
    {0x022410f0, Ov002_FitsNewEquipTarget},
    {0x02240ee4, Ov002_FitsAlternateMonsterTarget},
    {0x02240efc, Ov002_FitsSameSideAlternateMonster},
    {0x02240f44, Ov002_FitsAlternateSpellOrTrap},
    {0x02240a10, Ov002_FitsTwoOwnThenOpponent},
    {0x022420ec, Ov002_FitsOpponentThenOwnSlot},
    {0x02243508, Ov002_FitsTwoOpposingThenOwn},
    {0x021f6940, Ov002_IsOwnOccupiedMonsterSlot},
    {0x02243d28, Ov002_FitsUnusedOpponentMonsterZone},
    {0x021f27b4, fit_func_ov002_021f27b4},
    {0x021f208c, fit_func_ov002_021f208c},
    {0x0223fd74, Ov002_FitsUnchosenSlot},
    {0x021fa0ec, Ov002_IsUnselectedStatTribute},
    {0x02244cd8, Ov002_FitsAdjacentFreeMonsterZone},
    {0x02244e24, Ov002_FitsZoneBesideFirstTarget},
    {0x021e8a18, fit_Ov002_FitsSlotEquipTarget},
    {0x022575c8, Ov002_EffectFitsSlot},
    {0x021ea390, fit_func_ov002_021ea390},
    {0x02244b08, Ov002_FitsUnusedOpponentSpellZone},
    {0x0225764c, Ov002_EffectStillFitsSlot},
    {0x021e7584, Ov002_EffectFitsUnmarkedSlot},
    {0x021e961c, fit_func_ov002_021e961c},
    {0x021ebf40, fit_func_ov002_021ebf40},
    {0x021ef92c, fit_Ov002_FitsSlotMagicalDimension},
    {0x02210bf0, Ov002_FitsDarkMagicianTribute},
    {0x021e96a0, fit_func_ov002_021e96a0},
    {0x021ebe88, fit_func_ov002_021ebe88},
    {0x021ea2b4, Ov002_CanDestroyOtherFaceUpSpellTrap},
    {0x021e9e58, fit_func_ov002_021e9e58}
};

PcFit *pc_slot_filter(int reference) {
    for (unsigned i = 0; i < sizeof bindings / sizeof *bindings; ++i)
        if (reference == bindings[i].reference) return bindings[i].filter;
    pc_unknown_target_filter(8, reference);
}

static void select_slot(int kind, int player, int card, PcFit *filter) {
    if (gOv002_PlayerTypes[player] == 1) {
        Ov002_AiPickFilteredEffectTarget(player, card, filter);
        return;
    }
    for (unsigned i = 0; i < sizeof bindings / sizeof *bindings; ++i) {
        if (bindings[i].filter != filter) continue;
        Ov002Duel *duel = &gOv002_Duel;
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

void Ov002_StartKind10SlotSelection(int player, int card, PcFit *filter) {
    select_slot(10, player, card, filter);
}

/* The Spy only examines the opponent and the hand area. The common
 * selection callback supplies an index even when no card test is needed. */
int Ov002_GetOpponentHandAction(int player, int area, int index) {
    (void)index;
    return player != pc_list_owner()->side && area == 11 ? 0x800 : 0;
}

/* The previous chain entry is the record preceding the owner, never
 * an integer address read from the serialized owner word. */
static PcTrigger *previous_owner(int allow_primary_tail) {
    PcTrigger *owner = pc_list_owner();
    PcTrigger *chain = &gOv002_Chain.entries[32];
    /* 0228dc90 subtracts one complete record even at the first link.
     * Entry 31 is inside the same array. Serial Spell needs a real link. */
    if (allow_primary_tail && owner == chain)
        return &gOv002_Chain.entries[31];
    for (unsigned i = 1; i < 16; ++i)
        if (owner == &chain[i]) return &chain[i - 1];
    return NULL;
}

int Ov002_GetOwnListableHandAction(int player, int area, int index) {
    PcTrigger *owner = pc_list_owner();
    if (player != (owner->side ^ owner->flag14) || area != 11) return 0;
    if (owner->id == 0x183e) {
        owner = previous_owner(0);
        if (!owner) pc_missing_link("Serial Spell hand filter");
    }
    return Ov002_CountListableCards(player, owner->id, index) ? 0x800 : 0;
}

int Ov002_AiIsPreviousOpposingLinkTarget(int player, int slot) {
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
