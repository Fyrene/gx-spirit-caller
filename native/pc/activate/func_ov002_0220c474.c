#include "../../../src/overlay002/Ov002_CanActivateEndPhaseGraveRemoval.c"

#include "checks.h"

int check_Ov002_CanActivateEndPhaseGraveRemoval(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateEndPhaseGraveRemoval(card);
}
