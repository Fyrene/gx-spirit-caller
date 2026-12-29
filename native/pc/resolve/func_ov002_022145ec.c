struct Self022145ec {
    unsigned short card;
    unsigned short player : 1;
    unsigned short rest : 15;
};
struct State022145ec { char pad[0x5a8]; int state; };
extern struct State022145ec gOv002_Chain;
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern void Ov002_SetChosenListIndex(int index);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_AddDeckCardToHand(int a, void *b);
extern void Ov002_QueueDeckShuffle(int arg0);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void Ov002_RequestShowOtherDeck(int arg0);

int Ov002_ResolveSearchDeckWithAutoSelection(struct Self022145ec *self) {
    switch (gOv002_Chain.state) {
    case 128:
        if (Ov002_ListCards(self->player, self->card, 0))
            return 127;
        Ov002_ShowPrompt(self->player, 21);
        return 120;
    case 127:
        if (self->card == 0x139d)
            Ov002_OpenCardList(self->player, 6, self->card, 0);
        else
            Ov002_SetChosenListIndex(0);
        return 126;
    case 126:
        Ov002_AddDeckCardToHand(self->player, Ov002_GetChosenListCard());
        return 100;
    case 120:
        Ov002_RequestShowOtherDeck(1 - self->player);
        return 100;
    case 100:
        Ov002_QueueDeckShuffle(self->player);
        return 0;
    default:
        return 0;
    }
}


#include "adapter.h"

GX_TRIGGER(Ov002_ResolveSearchDeckWithAutoSelection)
