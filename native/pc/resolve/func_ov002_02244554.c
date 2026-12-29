#include "game/ov002_duel.h"

struct SelfDE04 {
    u16 id;
    u16 side : 1;
    u16 pad : 13;
    u16 flip : 1;
    u16 rest : 1;
};
struct Key { u32 id : 13; u32 b : 1; u32 pad : 8; u32 a : 8; u32 rest : 2; };
struct Node0223def4;
#include <stddef.h>

extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_GetChosenListArea(void);
extern void Ov002_AddListTarget(struct SelfDE04 *self, int arg1, int arg2, int arg3);
extern int Ov002_GetTargetCopy(struct Node0223def4 *self, int idx);
extern int Ov002_CountListableCards(int self, int arg1, int arg2);
#include "links/dispatch.h"
_Static_assert(offsetof(LegacyEvents, first_result) == 0x5b4, "EUR copy step");
int Ov002_ChooseListCopyThenEffectTargets(struct SelfDE04 *self, void *arg1) {
    int side = self->side ^ self->flip;
    switch (gOv002_Chain.first_result) {
    case 0:
        if (Ov002_CountListableCards(side, self->id, 0) == 0) return 1;
        Ov002_ShowPrompt(side, 0x5e);
        gOv002_Chain.first_result++;
        return 0;
    case 1:
        Ov002_OpenCardList(side, 6, self->id, 0);
        gOv002_Chain.first_result++;
        return 0;
    case 2: {
        struct Key *a = (struct Key *)Ov002_GetChosenListCard();
        int b = Ov002_GetChosenListArea();
        struct Key *c = (struct Key *)Ov002_GetChosenListCard();
        struct Key *d = (struct Key *)Ov002_GetChosenListCard();
        Ov002_AddListTarget(self, a->b, b, d->a * 2 + c->b);
        gOv002_Chain.first_result++;
        return 0;
    }
    case 3:
        self->id = gOv002_Duel.records[Ov002_GetTargetCopy((void *)self, 0)].id;
        void *record = self;
        side = pc_chain_dispatch(record, arg1, 1);
        self->id = 0x1935;
        if (side == 0) return 0;
        gOv002_Chain.first_result = 0;
        return 1;
    default:
        return 1;
    }
}

#include "adapter.h"
GX_RECORDS(Ov002_ChooseListCopyThenEffectTargets, 0)
