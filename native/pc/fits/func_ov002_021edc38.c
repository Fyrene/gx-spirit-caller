typedef struct { unsigned short id; unsigned short side:1; unsigned short rest:15; } Card;
typedef struct { unsigned int id:13; unsigned int flag:1; unsigned int pad:8; unsigned int value:8; unsigned int rest:2; } Slot;
typedef struct { unsigned short pad:6; unsigned short value:9; unsigned short rest:1; } Value;
extern char gOv002_Duel[];
extern int Ov002_IsTrapMonster(int a0, int a1);
extern int Ov002_CanTargetSlot(Card *card, int side, int slot);
int Ov002_FitsSlotTargetOtherSpellTrap(Card *card, int side, int slot) {
    int off;
    int pos;
    Slot *row;
    if (slot < 5) {
        if (Ov002_IsTrapMonster(side, slot) == 0) return 0;
    }
    off = (side & 1) * 0x868;
    pos = slot * 0x14;
    row = (Slot *)(off + gOv002_Duel + 0x30);
    if (((Slot *)((char *)row + pos))->id == 0) return 0;
    if (((Slot *)((char *)row + pos))->value * 2 + ((Slot *)((char *)row + pos))->flag == ((Value *)((char *)card + 4))->value) return 0;
    return Ov002_CanTargetSlot(card, side, slot) != 0;
}

#include "fits.h"

int fit_func_ov002_021edc38(void *card, int side, int slot)
{
    return Ov002_FitsSlotTargetOtherSpellTrap(card, side, slot);
}
