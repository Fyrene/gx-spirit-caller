#include "../../../src/overlay002/Ov002_CanActivateWithUnmarkedCopy.c"

#include "checks.h"

int check_Ov002_CanActivateWithUnmarkedCopy(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithUnmarkedCopy(card);
}
