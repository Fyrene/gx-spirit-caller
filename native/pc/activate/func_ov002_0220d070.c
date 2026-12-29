#include "../../../src/overlay002/Ov002_CanActivateWithCurrentTurnSlotEffect.c"

#include "checks.h"

int check_Ov002_CanActivateWithCurrentTurnSlotEffect(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithCurrentTurnSlotEffect(card);
}
