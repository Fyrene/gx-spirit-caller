#include "game/ov002_duel.h"

struct node { u16 id; u16 side:1; u16 rest:15; char pad[6]; u16 card; };
struct state { char pad[0x5a8]; int state; };
extern struct state gOv002_Chain;

extern int Card_GetDeckLimit(int id);
extern int Card_IsFusion(int unused0);
extern int Card_IsToken(int unused0);
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_CountOwnedOnFieldAndInGrave(int a, int b);
extern int Ov002_AddDeckCardToHand(int a, void *b);
extern void Ov002_QueueDeckShuffle(int arg0);
extern int Ov002_TryDestroyFirstTarget(void *self);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_GetCardListArgument(struct node *self);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void Ov002_RequestShowOtherDeck(int arg0);
int Ov002_ResolveGenerationShift(struct node *self) {
    switch (gOv002_Chain.state) {
    case 128: {
        int val, hi; unsigned char lo;
        if (Ov002_TryDestroyFirstTarget(self) == 0) return 0;
        val = Ov002_GetTargetSlot(self, 0);
        lo = val & 0xff;
        hi = (((u16)val) >> 8) & 0xff;
        self->card = gOv002_Duel.players[lo & 1].slots[hi].card.id;
        if (Card_IsFusion(self->card) != 0) return 0;
        if (Card_IsToken(self->card) != 0) return 0;
        return 127;
    }
    case 127: {
        int val = Ov002_GetCardListArgument(self);
        if (Ov002_ListCards(self->side, self->id, val) == 0) {
            Ov002_ShowPrompt(self->side, 0x15);
            return 120;
        } else {
            Ov002_ShowPrompt(self->side, 0x33);
            return 126;
        }
    }
    case 126: {
        int val = Ov002_GetCardListArgument(self);
        Ov002_OpenCardList(self->side, 6, self->id, val);
        return 125;
    }
    case 125: {
        int *val = Ov002_GetChosenListCard();
        Ov002_AddDeckCardToHand(self->side, val);
        return 100;
    }
    case 120: {
        int count = Ov002_CountOwnedOnFieldAndInGrave(self->side, self->card);
        if (count < Card_GetDeckLimit(self->card)) Ov002_RequestShowOtherDeck(1 - self->side);
        return 100;
    }
    case 100:
        Ov002_QueueDeckShuffle(self->side);
        return 0;
    default: return 0;
    }
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveGenerationShift)
