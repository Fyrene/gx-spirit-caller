#include "../../../src/overlay002/Ov002_CanActivateMagicalLabyrinth.c"

#include "checks.h"

int check_Ov002_CanActivateMagicalLabyrinth(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateMagicalLabyrinth(card);
}
