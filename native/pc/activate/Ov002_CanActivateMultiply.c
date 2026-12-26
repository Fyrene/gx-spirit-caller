#include "../../../src/overlay002/Ov002_CanActivateMultiply.c"

#include "checks.h"

int check_Ov002_CanActivateMultiply(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateMultiply(card);
}
