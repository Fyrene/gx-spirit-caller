#include "../../../src/overlay002/Ov002_CanActivateFuhRinKaZan.c"

#include "checks.h"

int check_Ov002_CanActivateFuhRinKaZan(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateFuhRinKaZan(card);
}
