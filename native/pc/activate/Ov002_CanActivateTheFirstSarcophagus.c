#include "../../../src/overlay002/Ov002_CanActivateTheFirstSarcophagus.c"

#include "checks.h"

int check_Ov002_CanActivateTheFirstSarcophagus(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateTheFirstSarcophagus(card);
}
