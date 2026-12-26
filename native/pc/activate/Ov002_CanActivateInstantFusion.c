#include "../../../src/overlay002/Ov002_CanActivateInstantFusion.c"

#include "checks.h"

int check_Ov002_CanActivateInstantFusion(void *card, void *context)
{
    return Ov002_CanActivateInstantFusion(card, context != 0);
}
