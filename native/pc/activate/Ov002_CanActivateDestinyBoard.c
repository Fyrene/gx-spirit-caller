#include "../../../src/overlay002/Ov002_CanActivateDestinyBoard.c"

#include "checks.h"

int check_Ov002_CanActivateDestinyBoard(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateDestinyBoard(card);
}
