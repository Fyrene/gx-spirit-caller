#include "game/ov002_duel.h"

typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 13;
    unsigned short bit14 : 1;
    unsigned short pad15 : 1;
} S021ff3bc;
typedef struct { char pad[0x5b4]; int state; } State;
extern int Ov002_CanActivateSpecialSummonWithFreeZone(S021ff3bc *, int);
extern int Ov002_StartOptionalActivation(S021ff3bc *, void *);
extern int Ov002_CountListableCards(int side, int arg1, int arg2);
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_RequestCardPrompt(int arg0, int arg1);
extern State gOv002_Chain;

int Ov002_StartOptionalSummonFromHand(S021ff3bc *p, void *arg) {
    int side = p->bit0 ^ p->bit14;
    unsigned int i;
    if (Ov002_CanActivateSpecialSummonWithFreeZone(p, arg != 0) == 0) return -1;
    i = 0;
    if (i < gOv002_Duel.players[side & 1].handCount) do {
        if (Ov002_CountListableCards(side, p->w0, i) != 0)
            return Ov002_StartOptionalActivation(p, arg);
        i++;
    } while (i < gOv002_Duel.players[side & 1].handCount);
    switch (gOv002_Chain.state) {
    case 0:
        Ov002_ShowPrompt(side, 0x122);
        gOv002_Chain.state++;
        return 0;
    case 1:
        Ov002_RequestCardPrompt(1 - side, 0x10d6);
        return -1;
    }
    return -1;
}

#include "adapter.h"
GX_RECORDS(Ov002_StartOptionalSummonFromHand, 0)
