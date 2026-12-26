#include "../../../src/overlay002/Ov002_CanActivateMinorGoblinOfficial.c"

#include "checks.h"

int check_Ov002_CanActivateMinorGoblinOfficial(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateMinorGoblinOfficial(card);
}
