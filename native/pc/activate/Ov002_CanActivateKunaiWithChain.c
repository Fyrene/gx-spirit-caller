#include "../../../src/overlay002/Ov002_CanActivateKunaiWithChain.c"

#include "checks.h"

int check_Ov002_CanActivateKunaiWithChain(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateKunaiWithChain(card);
}
