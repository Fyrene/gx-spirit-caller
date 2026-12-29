#include "../../../src/overlay002/Ov002_CanActivateZeroAttackerOnce.c"

#include "checks.h"

int check_Ov002_CanActivateZeroAttackerOnce(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateZeroAttackerOnce(card);
}
