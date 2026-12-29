#include "../../../src/overlay002/Ov002_CanActivateWithBothDecksNonempty.c"

#include "checks.h"

int check_Ov002_CanActivateWithBothDecksNonempty(void *card, void *context)
{
    (void)card;
    (void)context;
    return Ov002_CanActivateWithBothDecksNonempty();
}
