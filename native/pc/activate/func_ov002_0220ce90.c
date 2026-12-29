#include "../../../src/overlay002/Ov002_CanActivateWithSlotCounter.c"

#include "checks.h"

int check_Ov002_CanActivateWithSlotCounter(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithSlotCounter(card);
}
