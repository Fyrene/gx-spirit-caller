#include <stdlib.h>
extern int Ov002_FindFreeMonsterZoneUncapped(unsigned int a0);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_IsSummonTypeAllowed(unsigned int a0, int a1);
extern int Ov002_IsSummonAttributeValueAllowed(unsigned int a0, int a1);

int Ov002_CanActivateSummonTrapMonster(void *arg0, int unused1) {
    (void)unused1;
    int r4;
    int r5;

    if (Ov002_FindFreeMonsterZoneUncapped((*(unsigned short *)((char *)arg0 + 2) & 1)) < 0) {
        return 0;
    }
    if (Ov002_CanSpecialSummon((*(unsigned short *)((char *)arg0 + 2) & 1)) == 0) {
        return 0;
    }
    switch (*(unsigned short *)((char *)arg0 + 0)) {
    case 0x1472:
        r4 = 0x14;
        r5 = 5;
        break;
    case 0x1636:
        r4 = 0xE;
        r5 = 3;
        break;
    case 0x1809:
        r4 = 7;
        r5 = 5;
        break;
    case 0x1ACA:
        r4 = 7;
        r5 = 5;
        break;
    case 0x172F:
        r4 = 2;
        r5 = 2;
        break;
    default: abort(); /* Not a registered card for this predicate. */
    }
    if (Ov002_IsSummonTypeAllowed((*(unsigned short *)((char *)arg0 + 2) & 1), r4) == 0) {
        return 0;
    }
    if (Ov002_IsSummonAttributeValueAllowed((*(unsigned short *)((char *)arg0 + 2) & 1), r5) != 0) {
        return 1;
    }
    return 0;
}

#include "checks.h"

int check_Ov002_CanActivateSummonTrapMonster(void *card, void *context)
{
    return Ov002_CanActivateSummonTrapMonster(card, context != 0);
}
