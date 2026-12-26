#include "game/ov002_duel.h"

typedef int (*Ov002Callback)(int id);

int Ov002_CountInGraveWhere(int self, Ov002Callback cb)
{
    Ov002Player *player = &data_ov002_022cf16c.players[self & 1];
    int count = 0;
    /* A predicate can change the bound. Reload it after each call. */
    for (unsigned i = 0; i < player->graveCount; ++i)
        if (cb(player->grave[i].id) != 0)
            ++count;
    return count;
}
