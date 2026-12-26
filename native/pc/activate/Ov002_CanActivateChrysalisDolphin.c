#include "../../../src/overlay002/Ov002_CanActivateChrysalisDolphin.c"

#include "checks.h"

int check_Ov002_CanActivateChrysalisDolphin(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateChrysalisDolphin(card);
}
