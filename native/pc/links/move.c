#include "battle/move.h"
u32 Ov002_MoveSlotsByEffect(Card021c1e44 *, u32, int, int);
int Ov002_RemoveOwnSlotFromPlay(int player, int slot, int flags) {
    Card021c1e44 card = {.flag0 = player};
    u32 mask = 1u << (slot + player * 16);
    return (Ov002_MoveSlotsByEffect(&card, mask, 15, flags) & mask) != 0;
}
int Ov002_ReturnSlotToHandByCardId(int player, int slot, int other, u16 id) {
    Card021c1e44 card = {.f0 = id, .flag0 = player ^ other};
    u32 mask = 1u << (slot + player * 16);
    return (Ov002_MoveSlotsByEffect(&card, mask, 11, 0) & mask) != 0;
}

int Ov002_ReturnSlotToDeckByCardId(int player, int slot, int other, u16 id) {
    Card021c1e44 card = {.f0 = id, .flag0 = player ^ other};
    u32 mask = 1u << (slot + player * 16);
    return (Ov002_MoveSlotsByEffect(&card, mask, 13, 0) & mask) != 0;
}
