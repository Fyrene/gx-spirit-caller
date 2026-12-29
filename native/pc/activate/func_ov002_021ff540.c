/* Ov002_CanActivateLifePointChange: true if either word Ov002_ComputeEffectLifePointChanges fills is set. */
extern void Ov002_ComputeEffectLifePointChanges(void *a, int *out);
int Ov002_CanActivateLifePointChange(void *arg0) {
    int buf[2];
    Ov002_ComputeEffectLifePointChanges(arg0, buf);
    return buf[0] != 0 || buf[1] != 0;
}

#include "checks.h"

int check_Ov002_CanActivateLifePointChange(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateLifePointChange(card);
}
