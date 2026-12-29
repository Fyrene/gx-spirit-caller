#include "game/ov002_duel.h"

extern int Ov002_QueuePlaceSpellOrTrap(int a, int b, int c);
extern void Ov002_AppendChainReply(u32 packed, int index, void *q);
extern void Ov002_QueueEffectForEvent(u32 packed, int index);
extern unsigned int Card_GetType(int id);
extern void Ov002_QueueSetPlayerFlag(int arg0, int arg1, int arg2);

void Ov002_PlaceSelectedSpellOrTrap(int a, int b, void *q) {
    if (gOv002_Duel.actionState == 0) {
        gOv002_Duel.actionSlot = Ov002_QueuePlaceSpellOrTrap(gOv002_Duel.selectedPlayer, gOv002_Duel.selectedIndex, a);
        (gOv002_Duel.actionState)++;
        return;
    }
    if (a != 0) {
        if (b != 0) {
            Ov002_AppendChainReply(
                (((u32)gOv002_Duel.selectedPlayer << 31) & 0x80000000u) |
                (((u32)gOv002_Duel.actionSlot << 16) & 0x1f0000u) |
                (gOv002_Duel.selectedId & 0xffff),
                gOv002_Duel.selectedCopy & 0xffff, q);
        } else {
            Ov002_QueueEffectForEvent(
                (((u32)gOv002_Duel.selectedPlayer << 31) & 0x80000000u) |
                (((u32)gOv002_Duel.actionSlot << 16) & 0x1f0000u) |
                (gOv002_Duel.selectedId & 0xffff),
                gOv002_Duel.selectedCopy & 0xffff);
        }
        if (Card_GetType(gOv002_Duel.selectedId) == 0x16) {
            Ov002_QueueSetPlayerFlag(gOv002_Duel.selectedPlayer, 0x1a, 1);
        }
    }
    gOv002_Duel.selectionDone = 0;
}
