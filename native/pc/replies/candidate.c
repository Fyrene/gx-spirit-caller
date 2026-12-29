#include "selector.h"
#include "list_owner.h"
#include <stdlib.h>
typedef PcAiCard Card;
struct Card97050;
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_IsUsableByEitherPlayer(int x);
extern int Ov002_GetSlotCardId(int side, int zone);
extern int Ov002_CountInHand(int arg0, int arg1);
extern int Ov002_FindInHandById(int player, int arg1);
extern int Ov002_CanUseFaceUpEffect(Card *self, Card *other);
extern int Ov002_CanPlayHandOrSetCard(Card *self, Card *other);
extern void Ov002_RecordSelectedAction(int bit0, int val5, int val8, int flag);
extern int Ov002_AiShouldUseHandCard(int arg0);
extern int Ov002_AiShouldSkipActivation(struct Card97050 *card);
int Ov002_AiTryReplyCard(int side, const PcAiEntry *req, Card *other) {
    int id = req->card;
    int i, j, player, index;
    if (Card_GetType(id) == 23) {
        const LegacyEvents *events = &gOv002_Chain;
        /* EUR 0228bd08 skips a nonpositive signed count. A duplicate
         * returns before the next record, even with an oversized count. */
        const int count = (int)events->secondary_count;
        for (int k = 0; k < count; k++) {
            if (k == 16)
                abort();
            const PcTrigger *entry = &events->entries[32 + k];
            if (side == entry->side && id == entry->id)
                return 0;
        }
        if (Card_GetIcon(id) == 4 && Ov002_CountInHand(side, 0x19a3)) {
            int k = 5;
            for (; k < 10; k++) {
                if (id == Ov002_GetSlotCardId(side, k) &&
                    gOv002_Duel.players[side & 1].slots[k].active == 0) {
                    Card card = {0};
                    card.id = (u16)id;
                    card.side = (u16)side;
                    card.slot = (u16)k;
                    card.index = (u16)(gOv002_Duel.players[side & 1].slots[k].card.player +
                                      (gOv002_Duel.players[side & 1].slots[k].card.index << 1));
                    card.flag14 = 0;
                    if (Ov002_CanPlayHandOrSetCard(&card, other)) {
                        gOv002_Duel.selectionPlayer = side;
                        Ov002_RecordSelectedAction(side, k, 0, 3);
                        return 1;
                    }
                }
            }
        }
    }
    for (j = 0; j < 2; j++) {
        player = side ^ j;
        for (i = 0; i <= 10; i++) {
            if (id == Ov002_GetSlotCardId(player, i)) {
                if (player == side ||
                    (Card_IsUsableByEitherPlayer(id) && gOv002_Duel.players[player & 1].slots[i].active)) {
                    Card card = {0};
                    int valid;
                    card.id = (u16)id;
                    card.side = (u16)player;
                    card.slot = (u16)i;
                    card.index =
                        (u16)(gOv002_Duel.players[player & 1].slots[i].card.player +
                              (gOv002_Duel.players[player & 1].slots[i].card.index << 1));
                    card.flag14 = player != side;
                    if (gOv002_Duel.players[player & 1].slots[i].active)
                        valid = Ov002_CanUseFaceUpEffect(&card, other);
                    else
                        valid = Ov002_CanPlayHandOrSetCard(&card, other);
                    if (valid && !Ov002_AiShouldSkipActivation((struct Card97050 *)&card) &&
                        req->function(&card, other)) {
                        gOv002_Duel.selectionPlayer = side;
                        Ov002_RecordSelectedAction(player, i, 0, 3);
                        return 1;
                    }
                }
            }
        }
    }
    index = Ov002_FindInHandById(side, req->card);
    if (index >= 0 && Ov002_AiShouldUseHandCard(side)) {
        Ov002CardWord *row = &gOv002_Duel.players[side & 1].hand[index];
        Card card = {0};
        card.id = id;
        card.side = (u16)side;
        card.slot = 11;
        card.index = (u16)(row->player + (row->index << 1));
        if (Ov002_CanPlayHandOrSetCard(&card, other) && !Ov002_AiShouldSkipActivation((struct Card97050 *)&card) &&
            req->function(&card, other)) {
            gOv002_Duel.selectionPlayer = side;
            Ov002_RecordSelectedAction(side, 11, index, 3);
            return 1;
        }
    }
    return 0;
}
