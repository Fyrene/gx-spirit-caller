#include "game/ov002_duel.h"

extern int Card_HasSameName(int id, int other);

/* EUR 021ba6cc. The counter at 022cf17c belongs to the same player
 * as the card words. Keep the game's name aliases, including alternate art. */
int Ov002_CountInDeck(int side, int id)
{
    const Ov002Player *player = &data_ov002_022cf16c.players[side & 1];
    int count = 0;
    for (unsigned i = 0; i < player->deckCount; ++i) {
        if (Card_HasSameName(player->deck[i].id, id)) ++count;
    }
    return count;
}
