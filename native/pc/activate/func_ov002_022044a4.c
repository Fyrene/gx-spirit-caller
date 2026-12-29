#include "../../../src/overlay002/Ov002_CanActivateWithFaceUpDragon.c"

#include "checks.h"

int check_Ov002_CanActivateWithFaceUpDragon(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithFaceUpDragon(card);
}
