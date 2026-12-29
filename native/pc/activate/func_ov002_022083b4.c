#include "../../../src/overlay002/Ov002_CanActivateReplyToForcedDiscard.c"

#include "checks.h"

int check_Ov002_CanActivateReplyToForcedDiscard(void *card, void *context)
{
    return Ov002_CanActivateReplyToForcedDiscard(card, context);
}
