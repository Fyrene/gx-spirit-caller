#include "../../../src/overlay002/Ov002_CanActivateInspection.c"

#include "checks.h"

int check_Ov002_CanActivateInspection(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateInspection(card);
}
