#include "../../../src/overlay002/Ov002_CanActivateRemoveFromOpposingGrave.c"

#include "checks.h"

int check_Ov002_CanActivateRemoveFromOpposingGrave(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateRemoveFromOpposingGrave(card);
}
