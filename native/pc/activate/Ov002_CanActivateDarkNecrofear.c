#include "../../../src/overlay002/Ov002_CanActivateDarkNecrofear.c"

#include "checks.h"

int check_Ov002_CanActivateDarkNecrofear(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateDarkNecrofear(card);
}
