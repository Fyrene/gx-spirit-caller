#include "game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5b8]; int state; };
struct Self02240a10;
extern int gOv002_PlayerTypes[];
extern struct State gOv002_Chain;

extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_AddTarget(struct Self *self, int side, int slot);
#include "links/slot_selection.h"
extern PcFit Ov002_FitsTwoOwnThenOpponent;
extern int Ov002_IsTargetPicked(void);
extern int Ov002_AiPickFittingMonsterExcept(void *a, int b, int c, int d, int e);
int Ov002_ChooseTwoProngedAttack(struct Self *self) {
    int first, second;
    if (gOv002_PlayerTypes[self->side] == 1) {
        first = Ov002_AiPickFittingMonsterExcept(self, self->side, -1, -1, -1);
        if (first < 0) return 1;
        Ov002_AddTarget(self, self->side, first);
        second = Ov002_AiPickFittingMonsterExcept(self, self->side, -1, -1, first);
        if (second < 0) return 1;
        Ov002_AddTarget(self, self->side, second);
        second = Ov002_AiPickFittingMonsterExcept(self, 1-self->side, 1, 0, -1);
        if (second < 0) return 1;
        Ov002_AddTarget(self, 1-self->side, second);
        return 1;
    }
    switch (gOv002_Chain.state) {
    case 0:
        Ov002_ShowPrompt(self->side, 0x82);
        Ov002_StartSlotSelection(self->side, self->id, Ov002_FitsTwoOwnThenOpponent);
        gOv002_Chain.state++;
        return 0;
    case 2:
        Ov002_ShowPrompt(self->side, 0x83);
        Ov002_StartSlotSelection(self->side, self->id, Ov002_FitsTwoOwnThenOpponent);
        gOv002_Chain.state++;
        return 0;
    case 4:
        Ov002_ShowPrompt(self->side, 0x84);
        Ov002_StartSlotSelection(self->side, self->id, Ov002_FitsTwoOwnThenOpponent);
        gOv002_Chain.state++;
        return 0;
    case 1: case 3: case 5:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self, gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            gOv002_Chain.state++;
            return 0;
        } else {
            gOv002_Chain.state--;
        }
        return 0;
    }
    return 1;
}

#include "adapter.h"
GX_TRIGGER(Ov002_ChooseTwoProngedAttack)
