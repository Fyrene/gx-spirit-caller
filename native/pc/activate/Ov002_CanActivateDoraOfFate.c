#include "../../../src/overlay002/Ov002_CanActivateDoraOfFate.c"

#include "checks.h"

int check_Ov002_CanActivateDoraOfFate(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateDoraOfFate(card);
}
