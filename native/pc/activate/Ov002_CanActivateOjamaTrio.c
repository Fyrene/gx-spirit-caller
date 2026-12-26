#include "../../../src/overlay002/Ov002_CanActivateOjamaTrio.c"

#include "checks.h"

int check_Ov002_CanActivateOjamaTrio(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateOjamaTrio(card);
}
