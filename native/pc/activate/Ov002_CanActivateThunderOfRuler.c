#include "../../../src/overlay002/Ov002_CanActivateThunderOfRuler.c"

#include "checks.h"

int check_Ov002_CanActivateThunderOfRuler(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateThunderOfRuler(card);
}
