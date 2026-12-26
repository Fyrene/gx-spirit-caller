#include "../../../src/overlay002/Ov002_CanActivateDDDynamite.c"

#include "checks.h"

int check_Ov002_CanActivateDDDynamite(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateDDDynamite(card);
}
