#include "../../../src/overlay002/Ov002_CanActivateRemoveByStoredCount.c"

#include "checks.h"

int check_Ov002_CanActivateRemoveByStoredCount(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateRemoveByStoredCount(card);
}
