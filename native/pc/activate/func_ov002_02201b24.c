#include "../../../src/overlay002/Ov002_CanActivateOnOwnCardMovedByOpponent.c"

#include "checks.h"

int check_Ov002_CanActivateOnOwnCardMovedByOpponent(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateOnOwnCardMovedByOpponent(card);
}
