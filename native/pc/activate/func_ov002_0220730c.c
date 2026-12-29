#include "../../../src/overlay002/Ov002_CanActivateOnceIfNotAttacked.c"

#include "checks.h"

int check_Ov002_CanActivateOnceIfNotAttacked(void *card, void *context)
{
    return Ov002_CanActivateOnceIfNotAttacked(card, context);
}
