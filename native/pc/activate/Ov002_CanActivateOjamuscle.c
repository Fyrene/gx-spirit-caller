#include "../../../src/overlay002/Ov002_CanActivateOjamuscle.c"

#include "checks.h"

int check_Ov002_CanActivateOjamuscle(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateOjamuscle(card);
}
