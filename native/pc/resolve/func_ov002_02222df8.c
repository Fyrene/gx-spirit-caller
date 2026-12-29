#include "game/ov002_duel.h"

struct Self {
    u16 id;
    u16 side:1;
    u16 index:5;
    u16 pad2:10;
    u16 pad4:6;
    u16 value:9;
    u16 pad5:1;
};
struct State { char pad[0x5a8]; int mode; };
extern struct State gOv002_Chain;

extern void Ov002_SetChosenListIndex(int index);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_ReturnSlotToDeck(void *a, int b, int c);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern int Ov002_CanActivateEffect(void *p, void *q);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);
int Ov002_ResolveReturnSelfAndSummonFirstChoice(struct Self *self, void *q) {
    switch (gOv002_Chain.mode) {
    case 0x80: {
        Ov002Slot *row = gOv002_Duel.players[self->side & 1].slots;
        if (self->value != row[self->index].card.index * 2 + row[self->index].card.player)
            return 0;
        if (Ov002_CanActivateEffect(self, q) == 0)
            return 0;
        Ov002_ReturnSlotToDeck(self, self->side, self->index);
        return 0x7f;
    }
    case 0x7f: {
        int *p;
        Ov002_ListCards(self->side, self->id, 0);
        Ov002_SetChosenListIndex(0);
        p = Ov002_GetChosenListCard();
        Ov002_StartSpecialSummonAskPosition(self->side, p, 1, 0);
        return 0;
    }
    }
    return 0;
}

#include "adapter.h"

GX_RECORDS(Ov002_ResolveReturnSelfAndSummonFirstChoice, 0)
