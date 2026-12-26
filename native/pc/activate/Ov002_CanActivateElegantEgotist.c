#include "../../../src/overlay002/Ov002_CanActivateElegantEgotist.c"

#include "checks.h"

int check_Ov002_CanActivateElegantEgotist(void *card, void *context)
{
    return Ov002_CanActivateElegantEgotist(card, context != 0);
}
