/* 02259420, 02259058, 02259124. All three paths use the same selection
 * owner. The previous chain entry and target filter stay native pointers. */
#include "main_phase.h"
#include "duel_commands.h"
#include "game/ov002_selection.h"
#include <stddef.h>

extern int func_ov002_02258690(int card, int player, int slot);
extern int func_ov002_022589c0(u16 card, int player, int slot);
extern int func_ov002_02258d4c(u16 card, int player, int slot);
extern int func_ov002_022591e4(int player, int area);
extern int func_ov002_02259278(int player, int area);
extern int func_ov002_0226eb5c(int player, int copy, int mode, int kind);
extern int func_ov002_021fbf74(int player, int owner, int slot, ReactionCard *previous);
extern int func_ov002_021fc0c8(int player, int index, ReactionCard *previous);

static int pile_actions(int player, int area, int local, int deck_action)
{
    int result = func_ov002_022591e4(player, area);
    result |= func_ov002_02259278(player, area);
    if (player == local && area == 13) result |= deck_action;
    return result;
}

int pc_zone_actions(int player, int area, unsigned index, const ZoneContext *context)
{
    Ov002Duel *duel = &data_ov002_022cf16c;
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
            return area < 5 ? func_ov002_022589c0(id, player, slot)
                            : func_ov002_02258d4c(id, player, slot);
        }
        if (area == 11 && index < p->handCount)
            return func_ov002_02258690(p->hand[index].id, player, index);
        return pile ? pile_actions(player, area, context->local, 0x400) : 0;
    case 4: case 5: {
        int chained = duel->selectionKind == 5;
        ReactionCard *previous = chained ? context->previous : NULL;
        if (area == 11) {
            if (index >= p->handCount || duel->selectionPlayer != player) return 0;
            return func_ov002_021fc0c8(player, index, previous) ? 8 : 0;
        }
        if (pile) {
            if (chained) return func_ov002_022591e4(player, area);
            return pile_actions(player, area, context->local, 0);
        }
        return func_ov002_021fbf74(duel->selectionPlayer, player, slot, previous) ? 8 : 0;
    }
    case 6:
        if (player == context->local && area == 11 && index < p->handCount) {
            const Ov002CardWord *card = &p->hand[index];
            return func_ov002_0226eb5c(player, card->index * 2 + card->player,
                                       1, data_ov002_022cd300.option);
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
