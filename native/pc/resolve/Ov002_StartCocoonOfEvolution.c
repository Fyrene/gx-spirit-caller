#include "game/ov002_duel.h"
#include "duel_commands.h"
#include "adapter.h"

/* The EUR load at duel + 0x1d70 is an integer player index. */
int Ov002_StartCocoonOfEvolution(void) {
    Ov002_QueueSetPlayerFlag(data_ov002_022cf16c.selectedPlayer, 17, 1);
    return 1;
}

GX_NO_ARGUMENT(Ov002_StartCocoonOfEvolution)
