#include "../../../src/overlay002/Ov002_CanActivateMultiplicationOfAnts.c"

#include "checks.h"

int check_Ov002_CanActivateMultiplicationOfAnts(void *card, void *context)
{
    return Ov002_CanActivateMultiplicationOfAnts(card, context != 0);
}
