#include "../../../src/overlay002/Ov002_CanActivateDraggedDownIntoTheGrave.c"

#include "checks.h"

int check_Ov002_CanActivateDraggedDownIntoTheGrave(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateDraggedDownIntoTheGrave(card);
}
