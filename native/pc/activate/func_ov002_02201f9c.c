#include "../../../src/overlay002/Ov002_CanActivateRevealOrCountEffectMonsters.c"

#include "checks.h"

int check_Ov002_CanActivateRevealOrCountEffectMonsters(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateRevealOrCountEffectMonsters(card);
}
