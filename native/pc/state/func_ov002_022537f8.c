#include "game/ov002_duel.h"

extern int Ov002_CountActiveMonstersIncludingBattle(int id);
extern void Ov002_QueueSetFieldSpell(int id);

int func_ov002_022537f8(void)
{
    const Ov002Duel *duel = &data_ov002_022cf16c;
    int result = 0;
    for (int i = 0; i < 2; ++i) {
        const Ov002Slot *slot = &duel->players[i].slots[10];
        if (slot->card.id && slot->active && !(slot->flags & 6u) &&
            !(duel->leavingSlots & (1u << (10 + 16 * i))))
            result = slot->card.id;
    }
    if (!result && Ov002_CountActiveMonstersIncludingBattle(0x13a2))
        result = 0x10f4;
    if (duel->fieldSpell == result) return 0;
    Ov002_QueueSetFieldSpell(result);
    return 1;
}
