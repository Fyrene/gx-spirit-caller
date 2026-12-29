#include "../../../src/overlay002/Ov002_CanActivateSendFaceUpUmi.c"

#include "checks.h"

int check_Ov002_CanActivateSendFaceUpUmi(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateSendFaceUpUmi(card);
}
