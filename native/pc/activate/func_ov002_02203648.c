#include "../../../src/overlay002/Ov002_CanActivateWithTwoTributableMonsters.c"

#include "checks.h"

int check_Ov002_CanActivateWithTwoTributableMonsters(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithTwoTributableMonsters(card);
}
