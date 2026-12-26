#include "../../../src/overlay002/Ov002_CanActivateXingZhenHu.c"

#include "checks.h"

int check_Ov002_CanActivateXingZhenHu(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateXingZhenHu(card);
}
