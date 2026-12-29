#include "../../../src/overlay002/Ov002_CanActivateOnOpposingBattleDestruction.c"

#include "checks.h"

int check_Ov002_CanActivateOnOpposingBattleDestruction(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateOnOpposingBattleDestruction(card);
}
