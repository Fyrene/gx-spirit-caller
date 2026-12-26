#include "../../../src/overlay002/Ov002_CanActivateLightOfJudgment.c"

#include "checks.h"

int check_Ov002_CanActivateLightOfJudgment(void *card, void *context)
{
    return Ov002_CanActivateLightOfJudgment(card, context != 0);
}
