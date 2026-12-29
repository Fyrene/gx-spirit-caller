#include <stddef.h>
#include "game/ov002_effect.h"
#include "../../../src/overlay002/ov002_core.h"
struct CardD9 { unsigned id:13; unsigned flag:1; unsigned rest:8; unsigned number:8; unsigned end:2; };
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_OpenCardList(int player, int phase, int card, int arg);
extern char gOv002_Chain[];

extern int Ov002_ResolveFusionSummon(Ov002Effect *);
int Ov002_ResolveInstantFusion(Ov002Effect *self) {
    unsigned short flags = *(unsigned short *)((char *)self + 2);
    unsigned player = self->player ^ ((flags >> 14) & 1);
    switch (*(int *)(gOv002_Chain + 0x5a8)) {
    case 0x80:
        if (Ov002_CanActivateFusionFromList(self, NULL) == 0) return 0;
        Ov002_ShowPrompt(self->player, 0x5b);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(player, 6, self->id, 0);
        return 0x7e;
    case 0x7e:
        *(int *)(gOv002_Chain + 0x69c) = ((struct CardD9 *)Ov002_GetChosenListCard())->id;
        {
            struct CardD9 *card = (struct CardD9 *)Ov002_GetChosenListCard();
            *(int *)(gOv002_Chain + 0x6a0) = ((struct CardD9 *)Ov002_GetChosenListCard())->number * 2 + card->flag;
        }
        *(int *)(gOv002_Chain + 0x6a4) = 0;
        *(int *)(gOv002_Chain + 0x6b0) = 0;
        *(int *)(gOv002_Chain + 0x6ac) = 0;
        *(int *)(gOv002_Chain + 0x6b4) = 0;
        return 0x63;
    default:
        return Ov002_ResolveFusionSummon(self);
    }
}



#include "adapter.h"

GX_TRIGGER(Ov002_ResolveInstantFusion)
