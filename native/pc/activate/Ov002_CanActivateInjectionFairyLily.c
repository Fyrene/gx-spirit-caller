#include "../../../src/overlay002/Ov002_CanActivateInjectionFairyLily.c"

#include "checks.h"

int check_Ov002_CanActivateInjectionFairyLily(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateInjectionFairyLily(card);
}
