#include "summon.h"
#include "game/ov002_duel.h"
#include "commands/screen.h"

/* 02285984 / 022859b4 always snapshot both monster rows, including empty slots.
   The three callers use byte arrays with no alignment guarantee. */
typedef Ov002Slot MonsterRow[5];
_Static_assert(sizeof(MonsterRow) == 100, "EUR monster row");
void Ov002_AiSaveMonsterRows(void *backup, int player) {
    (void)player;
    Ov002_CopyDuelBytes(backup, gOv002_Duel.players[0].slots, sizeof(MonsterRow));
    Ov002_CopyDuelBytes((char *)backup + sizeof(MonsterRow),
                      gOv002_Duel.players[1].slots, sizeof(MonsterRow));
}
void Ov002_AiRestoreMonsterRows(void *backup, int player) {
    (void)player;
    Ov002_CopyDuelBytes(gOv002_Duel.players[0].slots, backup, sizeof(MonsterRow));
    Ov002_CopyDuelBytes(gOv002_Duel.players[1].slots,
                      (char *)backup + sizeof(MonsterRow), sizeof(MonsterRow));
}
