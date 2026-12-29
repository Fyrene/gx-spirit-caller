#include "../../../src/overlay002/Ov002_CanActivateSummonByHandEntry.c"

#include "checks.h"

int check_Ov002_CanActivateSummonByHandEntry(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateSummonByHandEntry(card);
}
