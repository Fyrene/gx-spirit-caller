/* Ov002_CanActivateMonsterRelief: family 3 sibling. */
extern int Ov002_CanActivateOnOpposingAttack(void *self, int arg);
extern int Ov002_CanActivateSummonFromHandList(void *self, int arg);

int Ov002_CanActivateMonsterRelief(void *self, int arg) {
    if (Ov002_CanActivateOnOpposingAttack(self, arg) == 0) return 0;
    return Ov002_CanActivateSummonFromHandList(self, arg) != 0;
}

#include "checks.h"

int check_Ov002_CanActivateMonsterRelief(void *card, void *context)
{
    return Ov002_CanActivateMonsterRelief(card, context != 0);
}
