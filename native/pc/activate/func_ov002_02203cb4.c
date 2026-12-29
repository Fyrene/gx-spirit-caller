#include "../../../src/overlay002/Ov002_CanActivateOnDefenceExceedingAttack.c"

#include "checks.h"

int check_Ov002_CanActivateOnDefenceExceedingAttack(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateOnDefenceExceedingAttack(card);
}
