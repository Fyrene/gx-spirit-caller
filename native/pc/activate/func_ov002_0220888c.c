#include "../../../src/overlay002/Ov002_CanActivateWithSlotFlag16Or17.c"

#include "checks.h"

int check_Ov002_CanActivateWithSlotFlag16Or17(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithSlotFlag16Or17(card);
}
