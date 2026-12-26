#include "../../../src/overlay002/Ov002_CanActivateTaunt.c"

#include "checks.h"

int check_Ov002_CanActivateTaunt(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateTaunt(card);
}
