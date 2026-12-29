#include "game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; };
struct F02203330_Self;
struct S022420ec;
struct State { char pad[0x5b8]; int step; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern int Ov002_CanActivateWithTargetsOnBothSides(struct F02203330_Self *self, int unused1);
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_AddTarget(struct Self *self, int side, int slot);
#include "links/slot_selection.h"
#include "resolve/adapter.h"
extern PcFit Ov002_EffectFitsSlot;
extern int Ov002_IsTargetPicked(void);
extern int Ov002_AiPickFittingMonsterExcept(void *a, int b, int c, int d, int e);
extern PcFit Ov002_FitsOpponentThenOwnSlot;
int Ov002_ChooseOneTargetEachSide(struct Self *self, void *other) {
    int first, second;
    int slot;
    switch (self->id) {
    case 0x1430: first = 0x94; second = 0x95; break;
    case 0x14b0: first = 0x64; second = 0x7c; break;
    case 0x1668: first = 0x64; second = 0x7c; break;
    default: pc_bad_effect_id(__func__, self->id);
    }
    switch (gOv002_Chain.step) {
    case 0:
        if (Ov002_CanActivateWithTargetsOnBothSides((struct F02203330_Self *)self, other != 0) == 0) return 1;
        if (gOv002_PlayerTypes[self->side] == 1) {
            slot = Ov002_AiPickFittingMonsterExcept(self, 1-self->side, 1, 1, -1);
            if (slot < 0) {
                for (slot=0; slot<=4; slot++) {
                    if (Ov002_EffectFitsSlot(self, 1-self->side, slot) != 0) break;
                }
            }
            Ov002_AddTarget(self, 1-self->side, slot);
            slot = Ov002_AiPickFittingMonsterExcept(self, self->side, -1, -1, -1);
            if (slot < 0) {
                for (slot=0; slot<=4; slot++) {
                    if (Ov002_EffectFitsSlot(self, self->side, slot) != 0) break;
                }
            }
            Ov002_AddTarget(self, self->side, slot);
            return 1;
        }
        Ov002_ShowPrompt(self->side, first);
        Ov002_StartSlotSelection(self->side, self->id, Ov002_FitsOpponentThenOwnSlot);
        gOv002_Chain.step++;
        return 0;
    case 2:
        Ov002_ShowPrompt(self->side, second);
        Ov002_StartSlotSelection(self->side, self->id, Ov002_FitsOpponentThenOwnSlot);
        gOv002_Chain.step++;
        return 0;
    case 1:
    case 3:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self, gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            gOv002_Chain.step++;
            return 0;
        }
        gOv002_Chain.step--;
        return 0;
    default: return 1;
    }
}

#include "adapter.h"
GX_RECORDS(Ov002_ChooseOneTargetEachSide, 0)
