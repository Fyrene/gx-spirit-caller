#include "../../../src/overlay002/Ov002_CanActivateCallOfTheMummy.c"

#include "checks.h"

int check_Ov002_CanActivateCallOfTheMummy(void *card, void *context)
{
    return Ov002_CanActivateCallOfTheMummy(card, context != 0);
}
