#include "../../../src/overlay002/Ov002_CanActivateListWithDiscard.c"

#include "checks.h"

int check_Ov002_CanActivateListWithDiscard(void *card, void *context)
{
    return Ov002_CanActivateListWithDiscard(card, context);
}
