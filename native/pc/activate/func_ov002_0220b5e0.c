#include "../../../src/overlay002/Ov002_CanActivateEquipFromList.c"

#include "checks.h"

int check_Ov002_CanActivateEquipFromList(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateEquipFromList(card);
}
