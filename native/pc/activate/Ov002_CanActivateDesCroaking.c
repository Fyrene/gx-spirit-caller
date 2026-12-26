#include "../../../src/overlay002/Ov002_CanActivateDesCroaking.c"

#include "checks.h"

int check_Ov002_CanActivateDesCroaking(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateDesCroaking(card);
}
