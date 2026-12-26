#include "../../../src/overlay002/Ov002_CanActivateCorpseOfYataGarasu.c"

#include "checks.h"

int check_Ov002_CanActivateCorpseOfYataGarasu(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateCorpseOfYataGarasu(card);
}
