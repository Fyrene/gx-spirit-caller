#include "../../../src/overlay002/Ov002_CanActivateDrawUnlessOpponentBlocks.c"

#include "checks.h"

int check_Ov002_CanActivateDrawUnlessOpponentBlocks(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateDrawUnlessOpponentBlocks(card);
}
