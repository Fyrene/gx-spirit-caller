struct Self02203580;
extern int Ov002_CanActivateSelfTributeOrMarkedRecovery(struct Self02203580 *, int);

#include "checks.h"

int check_Ov002_CanActivateSelfTributeOrMarkedRecovery(void *card, void *context)
{
    return Ov002_CanActivateSelfTributeOrMarkedRecovery(card, context != 0);
}
