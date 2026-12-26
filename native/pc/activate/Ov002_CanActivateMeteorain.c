#include "../../../src/overlay002/Ov002_CanActivateMeteorain.c"

#include "checks.h"

int check_Ov002_CanActivateMeteorain(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateMeteorain(card);
}
