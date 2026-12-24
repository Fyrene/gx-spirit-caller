/* 021b12bc and 022582b4. Use the actual pointer contract of 021e3354
 * and 022583b4, including for the null argument of local selections. */
#include "card_action.h"
#include <stdio.h>
#include <stdlib.h>

extern int Card_IsMonster(int id);
extern void func_ov002_022583b4(int activate, int chained, void *context);
extern void func_ov002_02254a2c(int player);
extern void func_ov002_021e311c(u32 packed, int index);
extern void func_ov002_021e3354(u32 packed, int index, void *context);
extern int Ov002_QueueChangePosition(int, int, int, int, int, int);

static void hand_effect(Ov002Duel *duel, int *blocked, void *context)
{
    if (duel->selectedId == 0xfee) {
        func_ov002_022583b4(1, 0, NULL);
        return;
    }
    *blocked = 1;
    func_ov002_02254a2c(duel->selectedPlayer);
    u32 packed = ((u32)duel->selectedPlayer << 31) | 0x4e0000 |
                 (duel->selectedId & 0xffff);
    int index = duel->selectedCopy & 0xffff;
    if (context)
        func_ov002_021e3354(packed, index, context);
    else
        func_ov002_021e311c(packed, index);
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
        func_ov002_022583b4(0, 0, NULL);
        return;
    case 3:
        switch (area) {
        case 11:
            if (Card_IsMonster(duel->selectedId))
                hand_effect(duel, blocked, NULL);
            else
                func_ov002_022583b4(1, 0, NULL);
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
