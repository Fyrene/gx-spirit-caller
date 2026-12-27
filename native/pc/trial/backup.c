#include "summon.h"
#include "game/ov002_duel.h"
#include "commands/screen.h"

/* 02285984 / 022859b4 always snapshot both monster rows, including empty slots.
   The three callers use byte arrays with no alignment guarantee. */
typedef Ov002Slot MonsterRow[5];
_Static_assert(sizeof(MonsterRow) == 100, "EUR monster row");
void func_ov002_02285984(void *backup, int player) {
    (void)player;
    func_ov002_0229cd70(backup, data_ov002_022cf16c.players[0].slots, sizeof(MonsterRow));
    func_ov002_0229cd70((char *)backup + sizeof(MonsterRow),
                      data_ov002_022cf16c.players[1].slots, sizeof(MonsterRow));
}
void func_ov002_022859b4(void *backup, int player) {
    (void)player;
    func_ov002_0229cd70(data_ov002_022cf16c.players[0].slots, backup, sizeof(MonsterRow));
    func_ov002_0229cd70(data_ov002_022cf16c.players[1].slots,
                      (char *)backup + sizeof(MonsterRow), sizeof(MonsterRow));
}
