#include "game/ov002_duel.h"

struct Obj { u16 id; u16 side:1; u16 slot:5; u16 rest:10; };
struct State { char pad[0x5b4]; int step; };
extern struct State gOv002_Chain;

extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_TributeOwnSlots(int arg0, int arg1);
extern int Ov002_EffectFitsSlot(void *a0, int a1, int a2);
extern void Ov002_StartKind10SlotSelection(int a, int b, int (*c)(void *, int, int));
extern int Ov002_IsTargetPicked(void);
int Ov002_StartHandOfNephthys(struct Obj *self) {
    switch (gOv002_Chain.step) {
    case 0:
        Ov002_ShowPrompt(self->side, 0x12);
        gOv002_Chain.step++;
        return 0;
    case 1:
        Ov002_StartKind10SlotSelection(self->side, 1, Ov002_EffectFitsSlot);
        gOv002_Chain.step++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            int player = gOv002_Duel.selectedPlayer;
            int slot = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
            int target = slot + (player << 4);
            int source = self->slot + (self->side << 4);
            unsigned mask = 1u << target;
            mask |= 1u << source;
            Ov002_TributeOwnSlots(self->side, mask);
            gOv002_Chain.step++;
            return 0;
        }
        gOv002_Chain.step--;
        return 0;
    default: return 1;
    }
}

#include "adapter.h"
GX_TRIGGER(Ov002_StartHandOfNephthys)
