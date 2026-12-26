#include "../../../src/overlay002/Ov002_CanActivateOjamaKing.c"

#include "checks.h"

int check_Ov002_CanActivateOjamaKing(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateOjamaKing(card);
}
