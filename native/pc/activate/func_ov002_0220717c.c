#include "../../../src/overlay002/Ov002_CanActivateWithListableHandEntry.c"

#include "checks.h"

int check_Ov002_CanActivateWithListableHandEntry(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithListableHandEntry(card);
}
