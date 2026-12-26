#include "../../../src/overlay002/Ov002_CanActivateSebeksBlessing.c"

#include "checks.h"

int check_Ov002_CanActivateSebeksBlessing(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateSebeksBlessing(card);
}
