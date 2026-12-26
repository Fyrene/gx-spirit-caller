#include "../../../src/overlay002/Ov002_CanActivateCyberdarkKeel.c"

#include "checks.h"

int check_Ov002_CanActivateCyberdarkKeel(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateCyberdarkKeel(card);
}
