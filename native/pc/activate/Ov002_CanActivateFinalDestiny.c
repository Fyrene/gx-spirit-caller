#include "../../../src/overlay002/Ov002_CanActivateFinalDestiny.c"

#include "checks.h"

int check_Ov002_CanActivateFinalDestiny(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateFinalDestiny(card);
}
