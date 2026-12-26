#include "../../../src/overlay002/Ov002_CanActivateChthonianBlast.c"

#include "checks.h"

int check_Ov002_CanActivateChthonianBlast(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateChthonianBlast(card);
}
