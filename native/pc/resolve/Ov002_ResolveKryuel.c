#include "game/ov002_duel.h"

struct node {
    u16 kind;
    u16 owner:1; u16 slot:5; u16 rest:10;
    u16 pad4;
    u16 count;
    u16 arr8[5];
    u16 f18;
};
struct Node;
struct State { char pad[0x5a8]; int state; };
extern struct State gOv002_Chain;
extern int gOv002_PlayerTypes[];

extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_EffectStillFitsSlot(void *arg0, int arg1, int arg2);
extern unsigned int Ov002_Random(unsigned int x);
extern int Ov002_AskForCoinChoice(int x);
extern void Ov002_RequestCoinToss(int arg0, int arg1, int arg2, int arg3);
extern int Ov002_ResolveDestroyTarget(void *x, int arg);
int Ov002_ResolveKryuel(struct node *self, int arg) {
    int pair;
    switch (gOv002_Chain.state) {
    case 0x80:
        if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0)) {
            pair = Ov002_GetTargetSlot(self, 0);
            if (Ov002_EffectStillFitsSlot(self, (unsigned char)pair, (unsigned char)((u16)pair >> 8))) {
                if (gOv002_PlayerTypes[self->owner] == 1)
                    gOv002_Duel.dialogResult = Ov002_Random(2);
                else
                    Ov002_AskForCoinChoice(0x38);
                return 0x7f;
            }
        }
        return 0;
    case 0x7f:
        Ov002_RequestCoinToss(self->owner, self->slot, 1, gOv002_Duel.dialogResult);
        return 0x7e;
    case 0x7e:
        if (gOv002_Duel.replyValues[1] == 0) return 0;
        return Ov002_ResolveDestroyTarget(self, arg);
    }
    return 0;
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveKryuel)
