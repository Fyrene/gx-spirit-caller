#include "../../../src/overlay002/Ov002_CanActivateSystemDown.c"

#include "checks.h"

int check_Ov002_CanActivateSystemDown(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateSystemDown(card);
}
