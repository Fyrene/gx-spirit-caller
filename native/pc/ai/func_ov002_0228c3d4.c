#include "../battle/ai.h"

extern int Ov002_GetSlotCardId(int player, int idx);
extern int func_ov002_021fbf74(int player, int side, int zone, PcAiCard *other);

int func_ov002_0228c3d4(int player, int target)
{
    const Ov002Slot *slots = data_ov002_022cf16c.players[player & 1].slots;
    for (int i = 5; i < 10; ++i) {
        if (slots[i].card.id && Ov002_GetSlotCardId(player, i) == target &&
            func_ov002_021fbf74(player, player, i, NULL))
            return 1;
    }
    return 0;
}
