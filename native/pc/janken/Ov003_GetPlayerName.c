#include "game/ov003_core.h"

char *Ov003_GetPlayerName(Janken *janken, int side) {
    (void)janken;
    int index = SIDE_INDEX(side);

    Text_SetLanguage(gSharedState_NameLanguages[index]);
    return gSharedState_PlayerNames[index];
}
