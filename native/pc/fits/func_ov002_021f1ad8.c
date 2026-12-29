extern int Ov002_GetSlotCardId(int player, int kind);
extern int Card_IsMonster(int who);
extern int Card_GetMaxCounters(int who);
extern int Ov002_GetSlotSpellCounterCount(int player, int kind);

extern char gOv002_Duel_SlotActive[];
extern char gOv002_Duel_SlotFlags[];

int Ov002_FitsSlotSpellCounterCapacity(void *unused0, int player, int kind)
{
    (void)unused0;
    int who = Ov002_GetSlotCardId(player, kind);
    unsigned short v1;
    unsigned int v2;
    int a, b;

    if (who == 0) {
        return 0;
    }

    v1 = *(unsigned short *)(gOv002_Duel_SlotActive + (player & 1) * 0x868 + kind * 20);
    if (v1 == 0) {
        return 0;
    }

    v2 = *(unsigned int *)(gOv002_Duel_SlotFlags + (player & 1) * 0x868 + kind * 20);
    if ((v2 >> 6) & 1) {
        return 0;
    }

    if (Card_IsMonster(who)) {
        if (kind >= 5) {
            return 0;
        }
    }
    if (!Card_IsMonster(who)) {
        if (kind < 5) {
            return 0;
        }
    }

    a = Ov002_GetSlotSpellCounterCount(player, kind);
    b = Card_GetMaxCounters(who);
    return (a < b) ? 1 : 0;
}

#include "fits.h"

int fit_func_ov002_021f1ad8(void *card, int side, int slot)
{
    return Ov002_FitsSlotSpellCounterCapacity(card, side, slot);
}
