#include "../../../src/overlay002/Ov002_CanActivateRoyalWritOfTaxation.c"

#include "checks.h"

int check_Ov002_CanActivateRoyalWritOfTaxation(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateRoyalWritOfTaxation(card);
}
