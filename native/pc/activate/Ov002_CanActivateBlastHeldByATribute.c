#include "../../../src/overlay002/Ov002_CanActivateBlastHeldByATribute.c"

#include "checks.h"

int check_Ov002_CanActivateBlastHeldByATribute(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateBlastHeldByATribute(card);
}
