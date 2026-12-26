#include "../../../src/overlay002/Ov002_CanActivateTimeMachine.c"

#include "checks.h"

int check_Ov002_CanActivateTimeMachine(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateTimeMachine(card);
}
