#include "../../../src/overlay002/Ov002_CanActivateAFeintPlan.c"

#include "checks.h"

int check_Ov002_CanActivateAFeintPlan(void *card, void *context)
{
    (void)card;
    (void)context;
    return Ov002_CanActivateAFeintPlan();
}
