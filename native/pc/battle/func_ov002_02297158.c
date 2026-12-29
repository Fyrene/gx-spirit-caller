#include "ai.h"
typedef PcAiCard Card;
struct Card97050 { unsigned short id; unsigned short player:1, unused:11, state:2, rest:2; };
_Static_assert(sizeof(Card) == 24, "AI card");
extern int Card_IsUsableByEitherPlayer(int x);
extern int Ov002_GetSlotCardId(int player, int index);
extern int Ov002_FindInHandById(int player, int arg1);
extern int Ov002_CanUseFaceUpEffect(Card *self, Card *other);
extern int Ov002_CanPlayHandOrSetCard(Card *self, Card *other);
extern void Ov002_RecordSelectedAction(int bit0, int val5, int val8, int flag);
extern int Ov002_AiShouldUseHandCard(int arg0);
extern int Ov002_AiShouldSkipActivation(struct Card97050 *card);
int Ov002_AiTryActivateCard(int player, const PcAiEntry *rec) {
    int (*handler)(Card *, Card *) = rec->function;
    int id = rec->card;
    int j;
    for (j = 0; j < 2; j++) {
        int i = 0;
        int side = player ^ j;
        for (; i <= 10; i++) {
            Ov002Slot *slot = &gOv002_Duel.players[side & 1].slots[i];
            Ov002CardWord *s = &slot->card;

            if (id != Ov002_GetSlotCardId(side, i)) continue;
            if ((slot->flags >> 6) & 1) continue;
            if (((slot->flags >> 1) | (slot->flags >> 2)) & 1) continue;
            if (side != player) {
                if (!Card_IsUsableByEitherPlayer(id) || !slot->active) continue;
            }
            {
            Card card = {0};
            int ok;
            card.id = (u16)id;
            card.side = (u16)side;
            card.slot = (u16)i;
            card.index = (u16)(s->player + (s->index << 1));
            card.flag14 = (u16)(side != player);
            if (slot->active != 0) {
                ok = Ov002_CanUseFaceUpEffect(&card, 0);
            } else {
                ok = Ov002_CanPlayHandOrSetCard(&card, 0);
            }
            if (!ok) continue;
            if (Ov002_AiShouldSkipActivation((struct Card97050 *)&card)) continue;
            if (!handler(&card, NULL)) continue;
            gOv002_Duel.selectionPlayer = player;
            Ov002_RecordSelectedAction(side, i, 0, 3);
            gOv002_Duel.actionRunning = 1;
            return 1;
            }
        }
    }
    {
        int index = Ov002_FindInHandById(player, rec->card);
        if (index >= 0 && Ov002_AiShouldUseHandCard(player)) {
            Card card = {0};
            {
                Ov002CardWord *s = gOv002_Duel.players[player & 1].hand;
                card.id = s[index].id;
                card.side = (u16)player;
                card.slot = 11;
                card.flag14 = 0;
                card.index = (u16)(s[index].player + (s[index].index << 1));
            }
            if (Ov002_CanPlayHandOrSetCard(&card, 0) && !Ov002_AiShouldSkipActivation((struct Card97050 *)&card) && handler(&card, NULL)) {
                gOv002_Duel.selectionPlayer = player;
                Ov002_RecordSelectedAction(player, 11, index, 3);
                gOv002_Duel.actionRunning = 1;
                return 1;
            }
        }
    }
    return 0;
}
