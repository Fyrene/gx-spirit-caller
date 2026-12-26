#include "../../../src/overlay002/Ov002_CanActivateKingOfTheSwamp.c"

#include "checks.h"

int check_Ov002_CanActivateKingOfTheSwamp(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateKingOfTheSwamp(card);
}
