#include "request/request.h"

struct Node {
    unsigned short f0;
    unsigned short side:1; unsigned short :15;
    unsigned short :2; unsigned short blocked:1; unsigned short :13;
    unsigned short f6;
    unsigned short previous;
};
struct State { char pad[0x5a8]; int state; };

extern struct State gOv002_Chain;

extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_QueueShowTargetCopy(int arg0, int arg1, int arg2);
extern void Ov002_QueueSendCardId(int arg0, int arg1);
extern void Ov002_QueueShowHandCard(int arg0, int arg1);
extern int Ov002_GetOpponentHandAction(int player, int area, int index);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
int Ov002_ResolveTheInexperiencedSpy(struct Node *self) {
    int side;
    int blocked = self->blocked;
    int previous = self->previous & 1;
    if (blocked) return 0;
    side = self->side;
    if (previous == side) return 0;
    if (gOv002_Duel.players[(1-side)&1].handCount == 0) return 0;
    switch (gOv002_Chain.state) {
    case 0x80:
        Ov002_ShowPrompt(side, 0xf4);
        Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_GetOpponentHandAction));
        return 0x7f;
    case 0x7f:
        if (Ov002_IsTargetPicked() == 0) return 0x80;
        {
            int side2 = gOv002_Duel.selectedPlayer;
            Ov002CardWord *keys = gOv002_Duel.players[side2&1].hand;
            int index = gOv002_Duel.selectedIndex;
            Ov002_QueueShowTargetCopy(side2, 0xb, keys[index].index*2+keys[index].player);
            Ov002_QueueSendCardId(side2, keys[index].id);
            Ov002_QueueShowHandCard(side2, keys[index].index*2+keys[index].player);
        }
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveTheInexperiencedSpy)
