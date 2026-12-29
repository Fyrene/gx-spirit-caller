/* 02259420, 02259058, 02259124. All three paths use the same selection
 * owner. The previous chain entry and target filter stay native pointers. */
#include "main_phase.h"
#include "duel_commands.h"
#include "game/ov002_selection.h"
#include <stddef.h>

extern int Ov002_GetHandActionMask(int card, int player, int slot);
extern int Ov002_GetMonsterActionMask(u16 card, int player, int slot);
extern int Ov002_GetSpellTrapActionMask(u16 card, int player, int slot);
extern int Ov002_GetAreaViewMask(int player, int area);
extern int Ov002_GetAreaEffectMask(int player, int area);
extern int Ov002_GetNormalSummonOrSetMaskByMode(int player, int copy, int mode, int kind);
extern int Ov002_CanActivateSlotAgainstEffect(int player, int owner, int slot, ReactionCard *previous);
extern int Ov002_CanActivateHandAgainstEffect(int player, int index, ReactionCard *previous);

static int pile_actions(int player, int area, int local, int deck_action)
{
    int result = Ov002_GetAreaViewMask(player, area);
    result |= Ov002_GetAreaEffectMask(player, area);
    if (player == local && area == 13) result |= deck_action;
    return result;
}

int pc_zone_actions(int player, int area, unsigned index, const ZoneContext *context)
{
    Ov002Duel *duel = &gOv002_Duel;
    if (!duel->selectionActive) return 0;
    const Ov002Player *p = &duel->players[player & 1];
    int slot = (int)(area + index);
    int pile = area >= 12 && area <= 15;
    switch (duel->selectionKind) {
    case 1:
        return pile ? pile_actions(player, area, context->local, 0x1000) : 0;
    case 2: case 3:
        if ((unsigned)area <= 10) {
            if (!p->slots[slot].card.id) return 0;
            int id = Ov002_GetSlotCardId(player, slot);
            return area < 5 ? Ov002_GetMonsterActionMask(id, player, slot)
                            : Ov002_GetSpellTrapActionMask(id, player, slot);
        }
        if (area == 11 && index < p->handCount)
            return Ov002_GetHandActionMask(p->hand[index].id, player, index);
        return pile ? pile_actions(player, area, context->local, 0x400) : 0;
    case 4: case 5: {
        int chained = duel->selectionKind == 5;
        ReactionCard *previous = chained ? context->previous : NULL;
        if (area == 11) {
            if (index >= p->handCount || duel->selectionPlayer != player) return 0;
            return Ov002_CanActivateHandAgainstEffect(player, index, previous) ? 8 : 0;
        }
        if (pile) {
            if (chained) return Ov002_GetAreaViewMask(player, area);
            return pile_actions(player, area, context->local, 0);
        }
        return Ov002_CanActivateSlotAgainstEffect(duel->selectionPlayer, player, slot, previous) ? 8 : 0;
    }
    case 6:
        if (player == context->local && area == 11 && index < p->handCount) {
            const Ov002CardWord *card = &p->hand[index];
            return Ov002_GetNormalSummonOrSetMaskByMode(player, card->index * 2 + card->player,
                                       1, gOv002_Selection.option);
        }
        break;
    case 7: case 9:
        if (context->filter && (area != 11 || index < p->handCount))
            return context->filter(player, area, index);
        break;
    case 8: case 10:
        if (context->slot_filter && slot <= 10) {
            if (context->slot_filter(context->source, player, slot)) return 0x800;
            duel->unk1d80 = 9;
        }
        break;
    }
    return 0;
}
