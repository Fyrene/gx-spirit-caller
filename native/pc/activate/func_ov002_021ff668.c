#include "../../../src/overlay002/Ov002_CanActivateWithTributableMonster.c"

#include "checks.h"

int check_Ov002_CanActivateWithTributableMonster(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithTributableMonster(card);
}
