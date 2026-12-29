#include "game/ov002_duel.h"

struct Self { unsigned short a; unsigned short player:1; unsigned short flags:15; };

extern int Ov002_GetFittingSlots(void *self);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_RemoveSlotsFromPlay(void *a, int b, int c);
extern int Card_HasSameName(int a, int b);
extern void *Ov002_GetCardWord(int player, int kind, int extra);
extern void Ov002_QueueRemoveFromPlayByHandCopy(int player, void *card, int flag);
extern void Ov002_QueueRemoveFromPlayByDeckId(int arg0,int arg1,int arg2,int arg3);
extern int Card_IsToken(int unused0);
extern int Card_IsFusion(int unused0);
extern void Ov002_QueueWait(int arg0);
extern void Ov002_QueueDeckShuffle(int arg0);
int Ov002_ResolveChainDisappearance(struct Self *self) {
    int i, side;
    int j;
    int flag = 0;
    int player = 1 - self->player;
    int mask = Ov002_GetFittingSlots(self);
    Ov002Player *p;
    Ov002_BeginEventGroup();
    Ov002_RemoveSlotsFromPlay(self, mask, 0);
    p = &gOv002_Duel.players[player & 1];
    for (side = 0; side < 2; side++) {
        int s = gOv002_Duel.turnPlayer ^ side;
        int bit = s * 16;
        Ov002Slot *slot = gOv002_Duel.players[s & 1].slots;
        for (i = 0; i <= 10; bit++, slot++, i++) {
            if (mask & (1 << bit)) {
                int id = slot->card.id;
                for (j = p->handCount - 1; j >= 0; j--) {
                    if (Card_HasSameName(p->hand[j].id, id)) {
                        void *card = Ov002_GetCardWord(player, 11, j);
                        Ov002_QueueRemoveFromPlayByHandCopy(player, card, player != self->player ? 1 : 0);
                    }
                }
                Ov002_QueueRemoveFromPlayByDeckId(player, id, 1, player != self->player ? 1 : 0);
                if (Card_IsToken(id) == 0) {
                    if (Card_IsFusion(id) == 0) flag = 1;
                }
            }
        }
    }
    Ov002_EndEventGroup();
    if (flag) {
        Ov002_QueueWait(15);
        Ov002_QueueDeckShuffle(player);
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveChainDisappearance)
