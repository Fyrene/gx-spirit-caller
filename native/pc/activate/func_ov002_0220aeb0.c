#include "../../../src/overlay002/Ov002_CanActivateEndPhaseWithHand.c"

#include "checks.h"

int check_Ov002_CanActivateEndPhaseWithHand(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateEndPhaseWithHand(card);
}
