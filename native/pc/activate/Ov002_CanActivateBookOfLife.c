#include "../../../src/overlay002/Ov002_CanActivateBookOfLife.c"

#include "checks.h"

int check_Ov002_CanActivateBookOfLife(void *card, void *context)
{
    return Ov002_CanActivateBookOfLife(card, context != 0);
}
