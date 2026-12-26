#include "game/ov000_story.h"

char *Ov000_GetDuelistName(int duelist, int unused) {
    (void)unused;
    return Duelist_GetShortName(duelist);
}
