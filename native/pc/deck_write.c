/* The second argument of both append operations is a card address.
 * Keep it intact through the call to the original word copier. */
#include "deck_write.h"
extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);

void Ov002_AddToExtraDeck(int player, const Ov002CardWord *card)
{
    Ov002Player *p=&data_ov002_022cf16c.players[player & 1];
    Ov002_CopyCardWord(&p->extra[p->extraCount],card);
    ++p->extraCount;
}

void Ov002_PutOnBottomOfDeck(int player, const Ov002CardWord *card)
{
    Ov002Player *p=&data_ov002_022cf16c.players[player & 1];
    Ov002_CopyCardWord(&p->deck[p->deckCount],card);
    ++p->deckCount;
}
