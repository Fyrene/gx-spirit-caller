#include "../../../src/overlay002/Ov002_CanActivateOptionHunter.c"

#include "checks.h"

int check_Ov002_CanActivateOptionHunter(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateOptionHunter(card);
}
