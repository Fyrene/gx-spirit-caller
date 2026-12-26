#include "../battle/ai.h"

extern int func_ov002_022815a4(int id, int flag);

int func_ov002_02281760(void *card, int player, int mode)
{
    (void)mode;
    int result = 0;
    const Ov002Slot *slots = data_ov002_022cf16c.players[player & 1].slots;
    for (int i = 0; i <= 4; ++i) {
        if (((slots[i].flags >> 8) & 1) &&
            Ov002_EffectFitsSlot(card, player, i) &&
            func_ov002_022815a4(slots[i].card.id, 0))
            ++result;
    }
    return result;
}
