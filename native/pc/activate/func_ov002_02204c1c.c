#include "../../../src/overlay002/Ov002_CanActivateSetSelfFaceDown.c"

#include "checks.h"

int check_Ov002_CanActivateSetSelfFaceDown(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateSetSelfFaceDown(card);
}
