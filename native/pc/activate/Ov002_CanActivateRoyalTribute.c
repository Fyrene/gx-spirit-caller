#include "../../../src/overlay002/Ov002_CanActivateRoyalTribute.c"

#include "checks.h"

int check_Ov002_CanActivateRoyalTribute(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateRoyalTribute(card);
}
