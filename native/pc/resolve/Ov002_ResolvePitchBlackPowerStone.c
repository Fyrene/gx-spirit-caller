typedef unsigned short u16;
struct Node { u16 f0; u16 side:1; u16 index:5; u16 rest:10; char pad[8]; u16 f12; };
struct node { char _pad[8]; u16 arr8[5]; u16 f18; };
extern int Ov002_GetSlotSpellCounterCount(int arg0, int arg1);
extern void Ov002_QueueChangeCappedCounters(int a, int b, int c);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern int Ov002_EffectStillFitsSlot(void *arg0, int arg1, int arg2);
int Ov002_ResolvePitchBlackPowerStone(struct Node *self) {
    int packed, a, b;
    if (self->f12 == 0) return 0;
    if (Ov002_IsTargetStillThere(self, 0, 0) != 0) {
        packed = Ov002_GetTargetSlot((struct node *)self, 0);
        a = packed & 0xff;
        b = ((u16)packed >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(self, a, b) != 0) {
            if (Ov002_GetSlotSpellCounterCount(self->side, self->index) != 0) {
                Ov002_QueueChangeCappedCounters(self->side, self->index, -1);
                Ov002_QueueChangeCappedCounters(a, b, 1);
            }
        }
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolvePitchBlackPowerStone)
