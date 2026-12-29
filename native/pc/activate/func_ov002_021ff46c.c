#include "game/ov002_duel.h"

typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 13;
    unsigned short bit14 : 1;
    unsigned short pad15 : 1;
} S021ff3bc;
extern int Ov002_CanActivateSpecialSummonWithFreeZone(S021ff3bc *p, int unused1);
extern int Ov002_CountListableCards(int player, int arg1, int arg2);

int Ov002_CanActivateSummonFromHandList(S021ff3bc *p, int unused1) {
    int xorbit = p->bit0 ^ p->bit14;
    unsigned int i;
    if (Ov002_CanActivateSpecialSummonWithFreeZone(p, unused1) == 0) return 0;
    i = 0;
    if (i < gOv002_Duel.players[xorbit & 1].handCount) {
        do {
            if (Ov002_CountListableCards(xorbit, p->w0, i) != 0) return 1;
            i++;
        } while (i < gOv002_Duel.players[xorbit & 1].handCount);
    }
    return 0;
}

#include "checks.h"

int check_Ov002_CanActivateSummonFromHandList(void *card, void *context)
{
    return Ov002_CanActivateSummonFromHandList(card, context != 0);
}
