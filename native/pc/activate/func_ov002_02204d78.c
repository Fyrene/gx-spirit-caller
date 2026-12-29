#include "game/ov002_effect.h"
/* Ov002_CanActivateTurnMonsterFaceDown: bail if Ov002_CountActiveCards(0x135D) fires, else report
 * Ov002_LacksPlayerEffect1A1B(bit0) nonzero. */
#include "../../../src/overlay002/ov002_core.h"

extern int Ov002_CountActiveCards(int code);
extern int Ov002_LacksPlayerEffect1A1B(int bit);

int Ov002_CanActivateTurnMonsterFaceDown(Ov002Effect *self, int unused1) {
    (void)unused1;
    if (Ov002_CountActiveCards(0x135D) != 0)
        return 0;
    return Ov002_LacksPlayerEffect1A1B(self->player) != 0;
}

#include "checks.h"

int check_Ov002_CanActivateTurnMonsterFaceDown(void *card, void *context)
{
    return Ov002_CanActivateTurnMonsterFaceDown(card, context != 0);
}
