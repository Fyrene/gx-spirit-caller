typedef unsigned short u16;
struct Self { u16 f0; u16 bit0:1; u16 rest:15; char pad[8]; u16 fc; };
struct State { char pad[0x5a8]; int mode; };
extern struct State gOv002_Chain;
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_ReturnGraveCardToHandOrExtra(struct Self *, int, int *);
extern int Ov002_AddDeckCardToHand(int a, void *b);
extern void Ov002_QueueDeckShuffle(int arg0);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void Ov002_RequestShowOtherDeck(int arg0);
int Ov002_ResolveDarkScorpionMeanaeTheThorn(struct Self *self) {
    int n = self->fc;
    switch (gOv002_Chain.mode) {
    case 128:
        if (Ov002_ListCards(self->bit0, self->f0, n) == 0) {
            if (n != 1) return 0;
            Ov002_ShowPrompt(self->bit0, 21);
            return 120;
        }
        Ov002_OpenCardList(self->bit0, 6, self->f0, n);
        return 127;
    case 127:
        if (n == 1) {
            Ov002_AddDeckCardToHand(self->bit0, Ov002_GetChosenListCard());
            return 100;
        }
        Ov002_ReturnGraveCardToHandOrExtra(self, self->bit0, Ov002_GetChosenListCard());
        return 0;
    case 120:
        Ov002_RequestShowOtherDeck(1 - self->bit0);
        return 100;
    case 100:
        Ov002_QueueDeckShuffle(self->bit0);
        return 0;
    }
    return 0;
}


#include "adapter.h"

GX_TRIGGER(Ov002_ResolveDarkScorpionMeanaeTheThorn)
