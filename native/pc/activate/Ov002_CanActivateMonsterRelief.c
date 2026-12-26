/* Ov002_CanActivateMonsterRelief: family 3 sibling. */
extern int func_ov002_022016bc(void *self, int arg);
extern int func_ov002_021ff46c(void *self, int arg);

int Ov002_CanActivateMonsterRelief(void *self, int arg) {
    if (func_ov002_022016bc(self, arg) == 0) return 0;
    return func_ov002_021ff46c(self, arg) != 0;
}

#include "checks.h"

int check_Ov002_CanActivateMonsterRelief(void *card, void *context)
{
    return Ov002_CanActivateMonsterRelief(card, context != 0);
}
