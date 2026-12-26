#include "../../../src/overlay002/Ov002_CanActivateCocoonOfEvolution.c"

#include "checks.h"

int check_Ov002_CanActivateCocoonOfEvolution(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateCocoonOfEvolution(card);
}
