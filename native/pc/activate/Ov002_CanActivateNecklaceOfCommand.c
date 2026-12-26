#include "../../../src/overlay002/Ov002_CanActivateNecklaceOfCommand.c"

#include "checks.h"

int check_Ov002_CanActivateNecklaceOfCommand(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateNecklaceOfCommand(card);
}
