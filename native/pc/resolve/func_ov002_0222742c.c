#include "game/ov002_duel.h"

struct S {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
};

struct State {
    char pad[0x5a8];
    int state;
};

extern struct State gOv002_Chain;

extern void Ov002_BeginEventGroup(void);
extern int Ov002_GetFittingSlots(void *self);
extern int Ov002_DestroySlots(void *a, int b);
extern void Ov002_SendHandCardToGrave(int a, void *b, int c);
extern void Ov002_EndEventGroup(void);

int Ov002_ResolveDestroyAndSendHandToGrave(struct S *self) {
    switch (gOv002_Chain.state) {
    case 0x80:
        Ov002_BeginEventGroup();
        Ov002_DestroySlots(self, Ov002_GetFittingSlots(self));
        return 0x7f;
    case 0x7f: {
        int player = 1 - self->bit0;
        if (gOv002_Duel.players[player & 1].handCount != 0) {
            Ov002_SendHandCardToGrave(player, gOv002_Duel.players[player & 1].hand, 0);
            return 0x7f;
        }
        Ov002_EndEventGroup();
        return 0;
    }
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveDestroyAndSendHandToGrave)
