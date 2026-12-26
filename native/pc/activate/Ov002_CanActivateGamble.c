#include "../../../src/overlay002/Ov002_CanActivateGamble.c"

#include "checks.h"

int check_Ov002_CanActivateGamble(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateGamble(card);
}
