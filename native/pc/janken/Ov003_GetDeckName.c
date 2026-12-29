#include "game/ov003_core.h"

char *Ov003_GetDeckName(Janken *janken, int side) {
    (void)janken;
    int index = SIDE_INDEX(side);

    Text_SetLanguage(gSharedState_DeckLanguages[index]);
    return gSharedState_DeckNames[index];
}
