#include "../../../src/overlay002/Ov002_CanActivateCemetaryBomb.c"

#include "checks.h"

int check_Ov002_CanActivateCemetaryBomb(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateCemetaryBomb(card);
}
