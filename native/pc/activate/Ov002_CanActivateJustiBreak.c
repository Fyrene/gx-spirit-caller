#include "../../../src/overlay002/Ov002_CanActivateJustiBreak.c"

#include "checks.h"

int check_Ov002_CanActivateJustiBreak(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateJustiBreak(card);
}
