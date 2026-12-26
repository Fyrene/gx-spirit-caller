#include "../../../src/overlay002/Ov002_CanActivateLastTurn.c"

#include "checks.h"

int check_Ov002_CanActivateLastTurn(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateLastTurn(card);
}
