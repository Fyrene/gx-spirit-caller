#include "selector.h"
#include "list_owner.h"
#include <stdlib.h>
typedef PcAiCard Card;
struct Card97050;
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int func_0203158c(int x);
extern int Ov002_GetSlotCardId(int side, int zone);
extern int Ov002_CountInHand(int arg0, int arg1);
extern int Ov002_FindInHandById(int player, int arg1);
extern int func_ov002_021fc1a0(Card *self, Card *other);
extern int func_ov002_021fc3e8(Card *self, Card *other);
extern void func_ov002_02259774(int bit0, int val5, int val8, int flag);
extern int func_ov002_022819d4(int arg0);
extern int func_ov002_02297050(struct Card97050 *card);
int func_ov002_0228bcd0(int side, const PcAiEntry *req, Card *other) {
    int id = req->card;
    int i, j, player, index;
    if (Card_GetType(id) == 23) {
        const LegacyEvents *events = &data_ov002_022ce288;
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
                    data_ov002_022cf16c.players[side & 1].slots[k].active == 0) {
                    Card card = {0};
                    card.id = (u16)id;
                    card.side = (u16)side;
                    card.slot = (u16)k;
                    card.index = (u16)(data_ov002_022cf16c.players[side & 1].slots[k].card.player +
                                      (data_ov002_022cf16c.players[side & 1].slots[k].card.index << 1));
                    card.flag14 = 0;
                    if (func_ov002_021fc3e8(&card, other)) {
                        data_ov002_022cf16c.selectionPlayer = side;
                        func_ov002_02259774(side, k, 0, 3);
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
                    (func_0203158c(id) && data_ov002_022cf16c.players[player & 1].slots[i].active)) {
                    Card card = {0};
                    int valid;
                    card.id = (u16)id;
                    card.side = (u16)player;
                    card.slot = (u16)i;
                    card.index =
                        (u16)(data_ov002_022cf16c.players[player & 1].slots[i].card.player +
                              (data_ov002_022cf16c.players[player & 1].slots[i].card.index << 1));
                    card.flag14 = player != side;
                    if (data_ov002_022cf16c.players[player & 1].slots[i].active)
                        valid = func_ov002_021fc1a0(&card, other);
                    else
                        valid = func_ov002_021fc3e8(&card, other);
                    if (valid && !func_ov002_02297050((struct Card97050 *)&card) &&
                        req->function(&card, other)) {
                        data_ov002_022cf16c.selectionPlayer = side;
                        func_ov002_02259774(player, i, 0, 3);
                        return 1;
                    }
                }
            }
        }
    }
    index = Ov002_FindInHandById(side, req->card);
    if (index >= 0 && func_ov002_022819d4(side)) {
        Ov002CardWord *row = &data_ov002_022cf16c.players[side & 1].hand[index];
        Card card = {0};
        card.id = id;
        card.side = (u16)side;
        card.slot = 11;
        card.index = (u16)(row->player + (row->index << 1));
        if (func_ov002_021fc3e8(&card, other) && !func_ov002_02297050((struct Card97050 *)&card) &&
            req->function(&card, other)) {
            data_ov002_022cf16c.selectionPlayer = side;
            func_ov002_02259774(side, 11, index, 3);
            return 1;
        }
    }
    return 0;
}
