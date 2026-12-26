#include "../../../src/overlay002/Ov002_CanActivateGatherYourMind.c"

#include "checks.h"

int check_Ov002_CanActivateGatherYourMind(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateGatherYourMind(card);
}
