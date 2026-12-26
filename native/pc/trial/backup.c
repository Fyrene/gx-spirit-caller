#include "summon.h"
#include "game/ov002_duel.h"
#include <string.h>

/* 02285984 / 022859b4 always snapshot both monster rows, including empty slots.
   The three callers use byte arrays with no alignment guarantee. */
typedef Ov002Slot MonsterRow[5];
_Static_assert(sizeof(MonsterRow) == 100, "EUR monster row");
void func_ov002_02285984(void *backup, int player) {
    (void)player;
    for (int side = 0; side < 2; side++)
        memcpy((char *)backup + side * sizeof(MonsterRow), data_ov002_022cf16c.players[side].slots,
               sizeof(MonsterRow));
}
void func_ov002_022859b4(void *backup, int player) {
    (void)player;
    for (int side = 0; side < 2; side++)
        memcpy(data_ov002_022cf16c.players[side].slots, (char *)backup + side * sizeof(MonsterRow),
               sizeof(MonsterRow));
}
