#include "../../../src/overlay002/Ov002_CanActivateStandbySelfRevival.c"

#include "checks.h"

int check_Ov002_CanActivateStandbySelfRevival(void *card, void *context)
{
    return Ov002_CanActivateStandbySelfRevival(card, context);
}
