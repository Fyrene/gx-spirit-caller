#include "../../../src/overlay002/Ov002_CanActivateTragedy.c"

#include "checks.h"

int check_Ov002_CanActivateTragedy(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateTragedy(card);
}
