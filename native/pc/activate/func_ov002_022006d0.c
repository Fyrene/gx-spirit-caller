#include "../../../src/overlay002/Ov002_CanActivateWithEnoughCardsToDraw.c"

#include "checks.h"

int check_Ov002_CanActivateWithEnoughCardsToDraw(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithEnoughCardsToDraw(card);
}
