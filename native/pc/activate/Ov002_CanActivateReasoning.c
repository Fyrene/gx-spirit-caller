#include "../../../src/overlay002/Ov002_CanActivateReasoning.c"

#include "checks.h"

int check_Ov002_CanActivateReasoning(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateReasoning(card);
}
