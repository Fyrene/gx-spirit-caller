typedef struct { unsigned short id; unsigned short bit : 1; } Self;
struct Global { char pad[0x5a8]; int state; };
extern struct Global gOv002_Chain;
extern int gOv002_PlayerTypes[];
extern void Ov002_QueueFlipCardDisplay(int arg0, int arg1, int arg2);
extern void Ov002_QueueSetHandOpen(int self_thing, int arg1);
extern void Ov002_QueueWait(int arg0);
extern int pc_request_reference(int (*)(int, int, int));
extern int Ov002_RejectRevealSelection(int, int, int);
extern int Ov002_EffectStillFitsSlot(void *arg0, int arg1, int arg2);
extern void Ov002_StartKind7LocalSelection(int arg0);
int Ov002_ResolveRevealHiddenCards(Self *self) {
    int special = 0;
    int j, i, player;
    if (self->id == 0x184d) special = 1;
    switch (gOv002_Chain.state) {
    case 0x80:
        if (special) Ov002_QueueSetHandOpen(1 - self->bit, 1);
        for (i = 0; i < 2; i++) {
            player = i ^ self->bit;
            for (j = 0; j <= 10; j++) {
                if (Ov002_EffectStillFitsSlot(self, player, j))
                    Ov002_QueueFlipCardDisplay(player, j, 1);
            }
        }
        if (gOv002_PlayerTypes[self->bit] == 1)
            Ov002_QueueWait(30);
        else
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_RejectRevealSelection));
        return 0x7f;
    case 0x7f:
        for (i = 0; i < 2; i++) {
            player = i ^ self->bit;
            for (j = 0; j <= 10; j++) {
                if (Ov002_EffectStillFitsSlot(self, player, j))
                    Ov002_QueueFlipCardDisplay(player, j, 0);
            }
        }
        if (special) Ov002_QueueSetHandOpen(1 - self->bit, 0);
        return 0;
    }
    return 0;
}


#include "adapter.h"

GX_TRIGGER(Ov002_ResolveRevealHiddenCards)
