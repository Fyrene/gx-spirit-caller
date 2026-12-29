#include "../../../src/overlay002/Ov002_CanActivateOpposingMonsterToGrave.c"

#include "checks.h"

int check_Ov002_CanActivateOpposingMonsterToGrave(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateOpposingMonsterToGrave(card);
}
