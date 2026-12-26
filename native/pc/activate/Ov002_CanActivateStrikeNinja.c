#include "../../../src/overlay002/Ov002_CanActivateStrikeNinja.c"

#include "checks.h"

int check_Ov002_CanActivateStrikeNinja(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateStrikeNinja(card);
}
