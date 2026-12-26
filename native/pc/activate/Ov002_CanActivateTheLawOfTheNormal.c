#include "../../../src/overlay002/Ov002_CanActivateTheLawOfTheNormal.c"

#include "checks.h"

int check_Ov002_CanActivateTheLawOfTheNormal(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateTheLawOfTheNormal(card);
}
