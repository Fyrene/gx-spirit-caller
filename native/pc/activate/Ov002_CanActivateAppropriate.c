#include "../../../src/overlay002/Ov002_CanActivateAppropriate.c"

#include "checks.h"

int check_Ov002_CanActivateAppropriate(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateAppropriate(card);
}
