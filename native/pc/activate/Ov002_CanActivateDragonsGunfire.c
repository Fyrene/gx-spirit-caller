extern int Ov002_CanActivateWithFaceUpDragon(void *);
int Ov002_CanActivateDragonsGunfire(void *arg0, int unused1) {
    (void)unused1;
    return Ov002_CanActivateWithFaceUpDragon(arg0) ? 2 : 0;
}

#include "checks.h"

int check_Ov002_CanActivateDragonsGunfire(void *card, void *context)
{
    return Ov002_CanActivateDragonsGunfire(card, context != 0);
}
