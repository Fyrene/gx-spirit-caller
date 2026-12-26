#include "../../../src/overlay002/Ov002_CanActivateGroundCollapse.c"

#include "checks.h"

int check_Ov002_CanActivateGroundCollapse(void *card, void *context)
{
    (void)card;
    (void)context;
    return Ov002_CanActivateGroundCollapse();
}
