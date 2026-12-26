#include "../../../src/overlay002/Ov002_CanActivateDestructionOfDestiny.c"

#include "checks.h"

int check_Ov002_CanActivateDestructionOfDestiny(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateDestructionOfDestiny(card);
}
