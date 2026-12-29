struct Ov002Self;
struct Slot { unsigned int id : 13; unsigned int rest : 19; };
extern char gOv002_Duel[];
extern char gOv002_Duel_SlotActive[];
extern int Ov002_IsTargetStillThere(struct Ov002Self *, int, int *);
extern int Ov002_EffectStillFitsSlot(void *arg0, int arg1, int arg2);
extern int Ov002_TryDestroySlot(struct Ov002Self *self, int player, int idx);
extern void Ov002_QueueFlipCardDisplay(int arg0, int arg1, int arg2);
extern void Ov002_QueueSendCardId(int arg0, int arg1);
extern void Ov002_QueueWait(int arg0);
int Ov002_ResolveRevealAndTestForDestruction(struct Ov002Self *self) {
    int packed;
    int player, idx;
    int id;
    int sideoff, slotoff;
    if (Ov002_IsTargetStillThere(self, 0, &packed)) {
        player = (unsigned char)packed;
        idx = (unsigned char)((unsigned short)packed >> 8);
        sideoff = (player & 1) * 0x868;
        slotoff = idx * 20;
        id = ((struct Slot *)(gOv002_Duel + sideoff + slotoff + 0x30))->id;
        if (id) {
            if (*(unsigned short *)(gOv002_Duel_SlotActive + sideoff + slotoff)) {
                if (Ov002_EffectStillFitsSlot(self, player, idx))
                    Ov002_TryDestroySlot(self, player, idx);
                return 0;
            }
            Ov002_QueueFlipCardDisplay(player, idx, 1);
            Ov002_QueueSendCardId(player, id);
            Ov002_QueueWait(30);
            *(unsigned short *)(gOv002_Duel_SlotActive + sideoff + slotoff) = 1;
            id = Ov002_EffectStillFitsSlot(self, player, idx);
            *(unsigned short *)(gOv002_Duel_SlotActive + sideoff + slotoff) = 0;
            if (id) {
                if (Ov002_TryDestroySlot(self, player, idx))
                    return 0;
            }
            Ov002_QueueFlipCardDisplay(player, idx, 0);
        }
    }
    return 0;
}






#include "adapter.h"

GX_TRIGGER(Ov002_ResolveRevealAndTestForDestruction)
