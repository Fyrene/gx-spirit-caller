#include "../battle/ai.h"

extern int Ov002_AiIsPriorityCard(int id, int flag);

int Ov002_AiCountPriorityMonsterTargets(void *card, int player, int mode)
{
    (void)mode;
    int result = 0;
    const Ov002Slot *slots = gOv002_Duel.players[player & 1].slots;
    for (int i = 0; i <= 4; ++i) {
        if (((slots[i].flags >> 8) & 1) &&
            Ov002_EffectFitsSlot(card, player, i) &&
            Ov002_AiIsPriorityCard(slots[i].card.id, 0))
            ++result;
    }
    return result;
}
