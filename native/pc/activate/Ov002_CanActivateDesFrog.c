#include "../../../src/overlay002/Ov002_CanActivateDesFrog.c"

#include "checks.h"

int check_Ov002_CanActivateDesFrog(void *card, void *context)
{
    return Ov002_CanActivateDesFrog(card, context != 0);
}
