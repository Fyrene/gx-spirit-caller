#include "../../../src/overlay002/Ov002_CanActivatePineappleBlast.c"

#include "checks.h"

int check_Ov002_CanActivatePineappleBlast(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivatePineappleBlast(card);
}
