#include "../../../src/overlay002/Ov002_CanActivateTriage.c"

#include "checks.h"

int check_Ov002_CanActivateTriage(void *card, void *context)
{
    return Ov002_CanActivateTriage(card, context != 0);
}
