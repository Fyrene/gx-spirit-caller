#include "ai.h"
typedef unsigned short u16;
typedef struct {
    u16 id;
    u16 side:1, zone:5, tag:6, mode:2, flip:1, rest:1;
    u16 pad4:6, code:9, pad5:1;
    char pad[14];
    unsigned int value;
} Card;
struct Card97050 { unsigned short id; unsigned short player:1, unused:11, state:2, rest:2; };
_Static_assert(sizeof(Card) == 24, "AI card");
extern int func_0203158c(int x);
extern int Ov002_GetSlotCardId(int player, int index);
extern int Ov002_FindInHandById(int player, int arg1);
extern int func_ov002_021fc1a0(Card *self, Card *other);
extern int func_ov002_021fc3e8(Card *self, Card *other);
extern void func_ov002_02259774(int bit0, int val5, int val8, int flag);
extern int func_ov002_022819d4(int arg0);
extern int func_ov002_02297050(struct Card97050 *card);
int func_ov002_02297158(int player, const CardFunctionEntry *rec) {
    int (*handler)(Card *, Card *) = rec->function;
    int id = rec->card;
    int j;
    for (j = 0; j < 2; j++) {
        int i = 0;
        int side = player ^ j;
        for (; i <= 10; i++) {
            Ov002Slot *slot = &data_ov002_022cf16c.players[side & 1].slots[i];
            Ov002CardWord *s = &slot->card;

            if (id != Ov002_GetSlotCardId(side, i)) continue;
            if ((slot->flags >> 6) & 1) continue;
            if (((slot->flags >> 1) | (slot->flags >> 2)) & 1) continue;
            if (side != player) {
                if (!func_0203158c(id) || !slot->active) continue;
            }
            {
            Card card = {0};
            int ok;
            card.id = (u16)id;
            card.side = (u16)side;
            card.zone = (u16)i;
            card.code = (u16)(s->player + (s->index << 1));
            card.flip = (u16)(side != player);
            if (slot->active != 0) {
                ok = func_ov002_021fc1a0(&card, 0);
            } else {
                ok = func_ov002_021fc3e8(&card, 0);
            }
            if (!ok) continue;
            if (func_ov002_02297050((struct Card97050 *)&card)) continue;
            if (!handler(&card, NULL)) continue;
            data_ov002_022cf16c.selectionPlayer = player;
            func_ov002_02259774(side, i, 0, 3);
            data_ov002_022cf16c.actionRunning = 1;
            return 1;
            }
        }
    }
    {
        int index = Ov002_FindInHandById(player, rec->card);
        if (index >= 0 && func_ov002_022819d4(player)) {
            Card card = {0};
            {
                Ov002CardWord *s = data_ov002_022cf16c.players[player & 1].hand;
                card.id = s[index].id;
                card.side = (u16)player;
                card.zone = 11;
                card.flip = 0;
                card.code = (u16)(s[index].player + (s[index].index << 1));
            }
            if (func_ov002_021fc3e8(&card, 0) && !func_ov002_02297050((struct Card97050 *)&card) && handler(&card, NULL)) {
                data_ov002_022cf16c.selectionPlayer = player;
                func_ov002_02259774(player, 11, index, 3);
                data_ov002_022cf16c.actionRunning = 1;
                return 1;
            }
        }
    }
    return 0;
}
