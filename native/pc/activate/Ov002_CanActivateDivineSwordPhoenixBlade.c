#include "../../../src/overlay002/Ov002_CanActivateDivineSwordPhoenixBlade.c"

#include "checks.h"

int check_Ov002_CanActivateDivineSwordPhoenixBlade(void *card, void *context)
{
    return Ov002_CanActivateDivineSwordPhoenixBlade(card, context != 0);
}
