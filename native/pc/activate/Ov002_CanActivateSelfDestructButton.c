#include "../../../src/overlay002/Ov002_CanActivateSelfDestructButton.c"

#include "checks.h"

int check_Ov002_CanActivateSelfDestructButton(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateSelfDestructButton(card);
}
