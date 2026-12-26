#include "../../../src/overlay002/Ov002_CanActivateJudgmentOfPharaoh.c"

#include "checks.h"

int check_Ov002_CanActivateJudgmentOfPharaoh(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateJudgmentOfPharaoh(card);
}
