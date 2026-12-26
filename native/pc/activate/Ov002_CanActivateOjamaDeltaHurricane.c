#include "../../../src/overlay002/Ov002_CanActivateOjamaDeltaHurricane.c"

#include "checks.h"

int check_Ov002_CanActivateOjamaDeltaHurricane(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateOjamaDeltaHurricane(card);
}
