#include "../../../src/overlay002/Ov002_CanActivateCathedralOfNobles.c"

#include "checks.h"

int check_Ov002_CanActivateCathedralOfNobles(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateCathedralOfNobles(card);
}
