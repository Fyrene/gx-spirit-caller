#include "game/ov002_duel.h"

struct Self { u16 id; u16 bit:1; u16 value:5; u16 rest:10; u16 pad[4]; u16 choice; };
struct State { char pad[0x5a8]; int state; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];
#include "links/slot_selection.h"
extern void Ov002_RequestMultipleDiceRolls(int arg0, int arg1, int arg2);
extern int Ov002_CountPlayerSlotsWhere(void *self, int player, int (*fn)(void *, int, int));
extern void Ov002_AskBetweenDieRolls(int p, unsigned int b, unsigned int c);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_DestroySlot(void *arg0, int arg1, int arg2);
int Ov002_ResolveRouletteBarrel(struct Self *self) {
    unsigned a, b;
    int i;
    switch (gOv002_Chain.state) {
    case 128:
        Ov002_RequestMultipleDiceRolls(self->bit, self->value, 2);
        return 127;
    case 127:
        b = gOv002_Duel.replyValues[1];
        a = gOv002_Duel.replyValues[0];
        if (a != b) {
            if (gOv002_PlayerTypes[self->bit] == 1) {
                if (a <= b) a = b;
                self->choice = a;
                if (Ov002_CountPlayerSlotsWhere(self, 1-self->bit, fit_func_ov002_021e9e58)) {
                    gOv002_Duel.dialogResult = 1 << a;
                } else {
                    b = gOv002_Duel.replyValues[1];
                    a = gOv002_Duel.replyValues[0];
                    if (a >= b) a = b;
                    gOv002_Duel.dialogResult = 1 << a;
                }
            } else {
                Ov002_AskBetweenDieRolls(0x140, 1, (1 << a) + (1 << b));
            }
        } else {
            gOv002_Duel.dialogResult = 1 << a;
        }
        return 126;
    case 126:
        for (i = 1; i <= 6; i++) {
            if (gOv002_Duel.dialogResult & (1 << i)) self->choice = i;
        }
        if (Ov002_CountSlotsWhere(self, fit_func_ov002_021e9e58) == 0) return 0;
        Ov002_ShowPrompt(self->bit, 0x6d);
        Ov002_StartSlotSelection(self->bit, self->id, fit_func_ov002_021e9e58);
        return 125;
    case 125:
        if (Ov002_IsTargetPicked() == 0) return 126;
        Ov002_DestroySlot(self, gOv002_Duel.selectedPlayer,
                          gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
        return 0;
    default:
        return 0;
    }
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveRouletteBarrel)
