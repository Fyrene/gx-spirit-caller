#include "../../../src/overlay002/Ov002_CanActivateTokenFeastevil.c"

#include "checks.h"

int check_Ov002_CanActivateTokenFeastevil(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateTokenFeastevil(card);
}
