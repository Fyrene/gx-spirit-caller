#include "../../../src/overlay002/Ov002_CanActivateNonAggressionArea.c"

#include "checks.h"

int check_Ov002_CanActivateNonAggressionArea(void *card, void *context)
{
    return Ov002_CanActivateNonAggressionArea(card, context != 0);
}
