typedef struct {
    unsigned int id : 13;
    unsigned int lo : 1;
    unsigned int mid : 8;
    unsigned int hi : 8;
} Row021ebb34;

typedef struct {
    char _pad[0x30];
    Row021ebb34 r;
    char _pad2[0x10];
} Slot021ebb34;

typedef struct {
    char _pad[0x30];
    Slot021ebb34 slots[5];
    char _pad2[0x868 - 0x30 - 5 * 0x40];
} Player021ebb34;

typedef struct {
    unsigned short f0;
    unsigned short f2;
    unsigned short a : 6;
    unsigned short key : 9;
} Self021ebb34;

extern char gOv002_Duel[];
extern char gOv002_Duel_SlotActive[];
extern int Ov002_IsTrapMonster(int player, int idx);
extern int Ov002_CanTargetSlot(Self021ebb34 *self, int player, int idx);
extern int Ov002_CanEffectDestroySlot(Self021ebb34 *self, int player, int idx, int flag);

int Ov002_FitsSlotNoblemanOfExtermination(Self021ebb34 *self, int player, int idx) {
    if (idx < 5) {
        if (Ov002_IsTrapMonster(player, idx) == 0)
            return 0;
    }
    int off = idx * 0x14;
    int poff = (player & 1) * 0x868;
    char *row = gOv002_Duel + poff;
    Row021ebb34 *slot = (Row021ebb34 *)(row + off + 0x30);
    if (slot->id == 0)
        return 0;
    Row021ebb34 *s2 = (Row021ebb34 *)(row + 0x30 + off);
    if (s2->lo + (s2->hi << 1) == self->key)
        return 0;
    if (Ov002_CanTargetSlot(self, player, idx) == 0)
        return 0;
    if (Ov002_CanEffectDestroySlot(self, player, idx, 1) == 0)
        return 0;
    return *(unsigned short *)(off + (gOv002_Duel_SlotActive + poff)) == 0;
}

#include "fits.h"

int fit_Ov002_FitsSlotNoblemanOfExtermination(void *card, int side, int slot)
{
    return Ov002_FitsSlotNoblemanOfExtermination(card, side, slot);
}
