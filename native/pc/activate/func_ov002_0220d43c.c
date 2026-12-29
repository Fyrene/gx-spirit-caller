#include "../../../src/overlay002/Ov002_CanActivateNeosFusionReturn.c"

#include "checks.h"

int check_Ov002_CanActivateNeosFusionReturn(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateNeosFusionReturn(card);
}
