#include "../../../src/overlay002/Ov002_CanActivateSendUmiWithHandOption.c"

#include "checks.h"

int check_Ov002_CanActivateSendUmiWithHandOption(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateSendUmiWithHandOption(card);
}
