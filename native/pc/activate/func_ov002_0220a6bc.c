#include "../../../src/overlay002/Ov002_CanActivateReturnUnmarkedRemovedSelf.c"

#include "checks.h"

int check_Ov002_CanActivateReturnUnmarkedRemovedSelf(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateReturnUnmarkedRemovedSelf(card);
}
