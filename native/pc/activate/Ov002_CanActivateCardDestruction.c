#include "../../../src/overlay002/Ov002_CanActivateCardDestruction.c"

#include "checks.h"

int check_Ov002_CanActivateCardDestruction(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateCardDestruction(card);
}
