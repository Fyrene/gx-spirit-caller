#include "../../../src/overlay002/Ov002_CanActivateNever.c"

#include "checks.h"

int check_Ov002_CanActivateNever(void *card, void *context)
{
    (void)card;
    (void)context;
    return Ov002_CanActivateNever();
}
