/* 021b12bc and 022582b4. Use the actual pointer contract of 021e3354
 * and 022583b4, including for the null argument of local selections. */
#include "card_action.h"
#include <stdio.h>
#include <stdlib.h>

extern int Card_IsMonster(int id);
extern void Ov002_PlaceSelectedSpellOrTrap(int activate, int chained, void *context);
extern void Ov002_PayChainEnergyCost(int player);
extern void Ov002_QueueEffectForEvent(u32 packed, int index);
extern void Ov002_AppendChainReply(u32 packed, int index, void *context);
extern int Ov002_QueueChangePosition(int, int, int, int, int, int);

void pc_hand_effect(Ov002Duel *duel, int *blocked, void *context)
{
    if (duel->selectedId == 0xfee) {
        Ov002_PlaceSelectedSpellOrTrap(1, 0, NULL);
        return;
    }
    *blocked = 1;
    Ov002_PayChainEnergyCost(duel->selectedPlayer);
    u32 packed = ((u32)duel->selectedPlayer << 31) | 0x4e0000 |
                 (duel->selectedId & 0xffff);
    int index = duel->selectedCopy & 0xffff;
    if (context)
        Ov002_AppendChainReply(packed, index, context);
    else
        Ov002_QueueEffectForEvent(packed, index);
    duel->selectionDone = 0;
}

static _Noreturn void missing(const char *name)
{
    fprintf(stderr, "Unbound card action %s\n", name);
    abort();
}
void pc_card_action(Ov002Duel *duel, int *blocked, const PcCardActions *ops)
{
    int area = duel->selectedArea;
    switch (duel->selectedAction) {
    case 8: case 9:
        Ov002_QueueChangePosition(duel->selectedPlayer, area + duel->selectedIndex,
                                  0, 0, 0, 0);
        break;
    case 5:
        if (!ops->flip) missing("02258384");
        ops->flip();
        return;
    case 6: case 4: case 2:
        if (!ops->summon) missing("02271a78");
        ops->summon(duel->selectedAction != 6, duel->selectedAction == 2,
                    duel->selectedAction != 2);
        return;
    case 7:
        Ov002_PlaceSelectedSpellOrTrap(0, 0, NULL);
        return;
    case 3:
        switch (area) {
        case 11:
            if (Card_IsMonster(duel->selectedId))
                pc_hand_effect(duel, blocked, NULL);
            else
                Ov002_PlaceSelectedSpellOrTrap(1, 0, NULL);
            return;
        case 12: case 13: case 14: case 15:
            if (!ops->list_effect) missing("02258500");
            ops->list_effect(0, duel->selectedPlayer, area);
            return;
        default:
            if (!ops->field_effect) missing("02258168");
            ops->field_effect(NULL);
            return;
        }
    case 10:
        if (!ops->confirm) missing("022585dc");
        ops->confirm();
        return;
    case 1:
        if (!ops->open_list) missing("Ov002_OpenCardList");
        ops->open_list(duel->selectedPlayer, area - 11, -1, area);
        break;
    }
    duel->selectionDone = 0;
}

/* 02258168. A face-down card is visible during dispatch only. */
extern void Ov002_QueueFlipCardForActivation(int player, int index);
void pc_field_effect(void *context)
{
    Ov002Duel *d = &gOv002_Duel;
    int side = d->selectedPlayer;
    int index = d->selectedArea + d->selectedIndex;
    if ((unsigned)index >= 12) missing("invalid field slot");
    Ov002Slot *slot = &d->players[side & 1].slots[index];
    unsigned saved = slot->active;
    unsigned mode = saved ? 3 : 0;
    if (!saved) {
        Ov002_QueueFlipCardForActivation(side,index);
        slot->active = 1;
    }
    u32 packed = ((u32)side << 31) | ((u32)(side != d->selectionPlayer) << 24)
               | (mode << 21) | ((u32)index << 16) | (d->selectedId & 0xffff);
    if (context) Ov002_AppendChainReply(packed,d->selectedCopy & 0xffff,context);
    else Ov002_QueueEffectForEvent(packed,d->selectedCopy & 0xffff);
    slot->active = saved;
    d->selectionDone = 0;
}
