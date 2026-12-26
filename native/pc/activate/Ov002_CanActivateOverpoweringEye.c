#include "../../../src/overlay002/Ov002_CanActivateOverpoweringEye.c"

#include "checks.h"

int check_Ov002_CanActivateOverpoweringEye(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateOverpoweringEye(card);
}
