#include "../../../src/overlay002/Ov002_CanActivateDarkSpiritOfTheSilent.c"

#include "checks.h"

int check_Ov002_CanActivateDarkSpiritOfTheSilent(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateDarkSpiritOfTheSilent(card);
}
