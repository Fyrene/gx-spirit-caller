#include "../../../src/overlay002/Ov002_CanActivateTributeWhileAheadOnLife.c"

#include "checks.h"

int check_Ov002_CanActivateTributeWhileAheadOnLife(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateTributeWhileAheadOnLife(card);
}
