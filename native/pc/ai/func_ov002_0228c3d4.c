#include "../battle/ai.h"

extern int Ov002_GetSlotCardId(int player, int idx);
extern int Ov002_CanActivateSlotAgainstEffect(int player, int side, int zone, PcAiCard *other);

int Ov002_AiHasUsableBackRowCopy(int player, int target)
{
    const Ov002Slot *slots = gOv002_Duel.players[player & 1].slots;
    for (int i = 5; i < 10; ++i) {
        if (slots[i].card.id && Ov002_GetSlotCardId(player, i) == target &&
            Ov002_CanActivateSlotAgainstEffect(player, player, i, NULL))
            return 1;
    }
    return 0;
}
