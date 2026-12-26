#include "../../../src/overlay002/Ov002_CanActivateTheEyeOfTruth.c"

#include "checks.h"

int check_Ov002_CanActivateTheEyeOfTruth(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateTheEyeOfTruth(card);
}
