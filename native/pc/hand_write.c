#include "deck_write.h"
#include <string.h>

extern int Card_IsToken(int id);
extern int Card_GetFrame(int id);
extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);
extern int func_ov002_021ba38c(int player,unsigned index,int *out);

/* 021c3754. A placement can pass a packed slot projection, a draw passes
 * an int. Both carry one complete card word, never a serialized address. */
int Ov002_AddToHand(int player,const void *word)
{
    Ov002CardWord card;
    _Static_assert(sizeof card==sizeof(int),"card word");
    memcpy(&card,word,sizeof card);
    if (!card.id) return 0;
    int token=Card_IsToken(card.id);
    if (token) return token;
    if (Card_GetFrame(card.id)==3) {
        /* EUR 021ba214..021ba220 leaves the incremented count in r0.
         * 021c37c4 calls it and returns without changing that register. */
        Ov002_AddToExtraDeck(card.player,&card);
        return data_ov002_022cf16c.players[card.player].extraCount;
    }
    Ov002Player *owner=&data_ov002_022cf16c.players[player&1];
    Ov002_CopyCardWord(&owner->hand[owner->handCount],&card);
    return ++owner->handCount;
}

int func_ov002_021ba4ec(int player)
{
    int local;
    int r = func_ov002_021ba38c(player, 0, &local);
    if (r == 0)
        return r;
    return Ov002_AddToHand(player, &local);
}
