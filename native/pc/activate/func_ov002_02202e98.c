#include "../../../src/overlay002/Ov002_CanActivateSpecialSummonByTribute.c"

#include "checks.h"

int check_Ov002_CanActivateSpecialSummonByTribute(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateSpecialSummonByTribute(card);
}
