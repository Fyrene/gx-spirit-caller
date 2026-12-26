struct Self;
extern int Ov002_CanActivateLastWill(struct Self *, int);

#include "checks.h"

int check_Ov002_CanActivateLastWill(void *card, void *context)
{
    return Ov002_CanActivateLastWill(card, context != 0);
}
