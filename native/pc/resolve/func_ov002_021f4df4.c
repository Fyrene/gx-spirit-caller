extern char gOv002_Duel[];
extern int Ov002_GetLifePointCost(void *self);
extern int Ov002_StartOptionalActivation(void *self, void *arg);
extern void Ov002_QueueLoseLifePointsAsCost(int player, int n);

struct Card {
    unsigned short pad0;
    unsigned short a : 1;
    unsigned short pad1 : 13;
    unsigned short b : 1;
    unsigned short pad2 : 1;
};

int Ov002_StartOptionalLifePointCost(struct Card *self, void *arg) {
    int player = self->a ^ self->b;
    int n = Ov002_GetLifePointCost(self);
    int r;
    if (*(int *)(gOv002_Duel + (player & 1) * 0x868) <= n) return -1;
    r = Ov002_StartOptionalActivation(self, arg);
    if (r == 1) Ov002_QueueLoseLifePointsAsCost(player, n);
    return r;
}

#include "adapter.h"
GX_RECORDS(Ov002_StartOptionalLifePointCost, 0)
