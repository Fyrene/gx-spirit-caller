typedef unsigned short u16;
struct Self { u16 id; u16 side:1, pad:13, flag:1, tail:1; };
extern char gOv002_Chain[];
extern char gOv002_Duel_DeckCount[];
extern int Ov002_GetCardListArgument(struct Self *self);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_OpenCardList(int player, int phase, int card, int arg);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_AddDeckCardToHand(int a, int *b);
extern void Ov002_RequestShowOtherDeck(int arg0);
extern void Ov002_QueueDeckShuffle(int arg0);
int Ov002_ResolveAddDeckChoiceToHand(struct Self *self, int unused1) {
    (void)unused1;
    int player = self->side ^ self->flag;
    switch (*(int *)(gOv002_Chain + 0x5a8)) {
    case 0x80:
        if (*(int *)(gOv002_Duel_DeckCount + (self->side & 1) * 0x868) == 0) return 0;
        if (Ov002_ListCards(player, self->id, Ov002_GetCardListArgument(self)) == 0) {
            Ov002_ShowPrompt(player, 0x15);
            return 0x78;
        } else {
            Ov002_ShowPrompt(player, 0x33);
            return 0x7e;
        }
    case 0x7e:
        Ov002_OpenCardList(player, 6, self->id, Ov002_GetCardListArgument(self));
        return 0x7d;
    case 0x7d:
        Ov002_AddDeckCardToHand(player, Ov002_GetChosenListCard());
        return 0x64;
    case 0x78:
        Ov002_RequestShowOtherDeck(1-player);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(player);
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveAddDeckChoiceToHand)
