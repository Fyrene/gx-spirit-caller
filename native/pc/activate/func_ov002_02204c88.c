#include "../../../src/overlay002/Ov002_CanActivateAttackedFaceDownDefender.c"

#include "checks.h"

int check_Ov002_CanActivateAttackedFaceDownDefender(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateAttackedFaceDownDefender(card);
}
