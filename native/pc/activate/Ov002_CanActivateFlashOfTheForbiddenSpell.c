#include "../../../src/overlay002/Ov002_CanActivateFlashOfTheForbiddenSpell.c"

#include "checks.h"

int check_Ov002_CanActivateFlashOfTheForbiddenSpell(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateFlashOfTheForbiddenSpell(card);
}
