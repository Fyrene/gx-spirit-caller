#include "game/ov002_duel.h"

extern int Ov002_CountActiveMonstersIncludingBattle(int id);
extern void Ov002_QueueSetFieldSpell(int id);

int func_ov002_022537f8(void)
{
    const Ov002Duel *duel = &data_ov002_022cf16c;
    int i, shift;
    int result = 0;
    u32 flags = duel->leavingSlots;
    for (i = 0, shift = 10; i < 2; i++, shift += 16) {
        const Ov002Slot *slot = &duel->players[i].slots[10];
        int id = slot->card.id;
        if (id != 0 && slot->active != 0 && (slot->flags & 6u) == 0 &&
            (flags & (1u << shift)) == 0) {
            result = id;
        }
    }
    if (result == 0) {
        if (Ov002_CountActiveMonstersIncludingBattle(0x13a2)) result = 0x10f4;
    }
    if (duel->fieldSpell == result) return 0;
    Ov002_QueueSetFieldSpell(result);
    return 1;
}
