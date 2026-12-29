struct Self { unsigned short id; unsigned short side:1; };
extern char gOv002_Chain[];
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_GetChosenListArea(void);
extern int Ov002_ReturnGraveCardToHandOrExtra(struct Self *, int, int *);
extern int Ov002_AddDeckCardToHand(int a, void *b);
extern void Ov002_QueueDeckShuffle(int);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void Ov002_RequestShowOtherDeck(int);
int Ov002_ResolveEmblemOfDragonDestroyer(struct Self *self) {
    switch (*(int *)(gOv002_Chain + 0x5a8)) {
    case 128:
        if (Ov002_ListCards(self->side, self->id, 0) == 0) {
            Ov002_ShowPrompt(self->side, 0x15);
            return 120;
        } else {
            Ov002_ShowPrompt(self->side, 0x37);
            return 126;
        }
    case 126:
        Ov002_OpenCardList(self->side, 6, self->id, 0);
        return 125;
    case 125:
        switch (Ov002_GetChosenListArea()) {
        case 13: Ov002_AddDeckCardToHand(self->side, Ov002_GetChosenListCard()); break;
        case 14: Ov002_ReturnGraveCardToHandOrExtra(self, self->side, Ov002_GetChosenListCard()); break;
        }
        return 100;
    case 120:
        Ov002_RequestShowOtherDeck(1 - self->side);
        return 100;
    case 100:
        Ov002_QueueDeckShuffle(self->side);
        return 0;
    }
    return 0;
}


#include "adapter.h"

GX_TRIGGER(Ov002_ResolveEmblemOfDragonDestroyer)
