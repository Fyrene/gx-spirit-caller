#include "summon.h"
#include "game/ov002_duel.h"
unsigned Card_GetType(int id);
unsigned Card_GetIcon(int id);
int func_ov002_021bd45c(int player, int icon) {
    const Ov002Player *p = &data_ov002_022cf16c.players[player & 1];
    int count = 0;
    for (u32 i = 0; i < p->graveCount; i++) {
        int id = p->grave[i].id;
        if (Card_GetType(id) == 0x16 && Card_GetIcon(id) == (unsigned)icon)
            ++count;
    }
    return count;
}
