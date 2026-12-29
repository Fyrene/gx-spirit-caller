#include "../../../src/overlay002/Ov002_CanActivateGraveReplyToSpecificAttack.c"

#include "checks.h"

int check_Ov002_CanActivateGraveReplyToSpecificAttack(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateGraveReplyToSpecificAttack(card);
}
