typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 13;
    unsigned short bit14 : 1;
    unsigned short pad15 : 1;
} S021ff3bc;

extern int Ov002_CountFreeMonsterZonesFor(S021ff3bc *, int);
extern int Ov002_CanSpecialSummon(int a);

int Ov002_CanActivateSpecialSummonWithFreeZone(S021ff3bc *p, int unused1) {
    (void)unused1;
    int xorbit = p->bit0 ^ p->bit14;
    if (Ov002_CountFreeMonsterZonesFor(p, xorbit) == 0) {
        return 0;
    }
    return Ov002_CanSpecialSummon(xorbit) != 0;
}

#include "checks.h"

int check_Ov002_CanActivateSpecialSummonWithFreeZone(void *card, void *context)
{
    return Ov002_CanActivateSpecialSummonWithFreeZone(card, context != 0);
}
