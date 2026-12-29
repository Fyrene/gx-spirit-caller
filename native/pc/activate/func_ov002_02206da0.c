#include "../../../src/overlay002/Ov002_CanActivateOnNamedMonsterSentToGrave.c"

#include "checks.h"

int check_Ov002_CanActivateOnNamedMonsterSentToGrave(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateOnNamedMonsterSentToGrave(card);
}
