#include "../../../src/overlay002/Ov002_CanActivateKuriboh.c"

#include "checks.h"

int check_Ov002_CanActivateKuriboh(void *card, void *context)
{
    return Ov002_CanActivateKuriboh(card, context != 0);
}
