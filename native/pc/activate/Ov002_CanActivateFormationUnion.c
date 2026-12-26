#include "../../../src/overlay002/Ov002_CanActivateFormationUnion.c"

#include "checks.h"

int check_Ov002_CanActivateFormationUnion(void *card, void *context)
{
    return Ov002_CanActivateFormationUnion(card, context != 0);
}
