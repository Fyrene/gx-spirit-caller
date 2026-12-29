#include "move.h"


extern unsigned int Card_GetType(int id);
extern int Ov002_CountActiveCardsOf(int player, int code, int arg);
extern int Ov002_IsSlotUnaffectedByEffect(Card021c1e44 *a0, int a1, int a2);
extern int Ov002_CanEffectDestroySlot(Card021c1e44 *a0, int a1, int a2, int a3);
extern int Ov002_CanRemoveSlotFromPlay(int self, int arg1, int id);
int Ov002_CanMoveSlotByEffect(Card021c1e44 *a, int player, int slot, int mode, int check)
{
    int id = gOv002_Duel.players[player & 1].slots[slot].card.id;
    if (id == 0) return 0;
    if (gOv002_Duel.leavingSlots & (1 << (slot + (player << 4)))) return 0;
    if (Ov002_IsSlotUnaffectedByEffect(a, player, slot) != 0) return 0;
    if (check != 0) {
        if (Ov002_CanEffectDestroySlot(a, player, slot, 0) == 0) return 0;
    }
    if (mode == 15) {
        if (Ov002_CanRemoveSlotFromPlay(player, slot, a->f0) == 0) return 0;
    }
    if (check != 0 && id == 0x169f && gOv002_Duel.players[player & 1].slots[slot].active != 0 && player == 1 - (a->flag0 ^ a->flag14)) {
        if (Ov002_CountActiveCardsOf(player, 0x1683, -1) != 0) return 0;
    }
    if (a->flag4 && check != 0 && player == 1 - (a->flag0 ^ a->flag14) && slot >= 5 && Card_GetType(id) == 0x17) {
        if (id != 0x1258 || !((gOv002_Duel.players[player & 1].slots[slot].flags >> 3) & 1)) return 0;
    }
    return 1;
}
