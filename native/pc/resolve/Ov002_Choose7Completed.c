#include "game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; };
struct S0223dad0;
struct State { char pad[0x5b8]; int state; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern int Ov002_AiChooseEffectTarget(struct Self *, void *, int);
extern void Ov002_AppendEffectChoice(struct S0223dad0 *, unsigned short);
extern void Ov002_ShowPrompt(int, int);
extern int fit_Ov002_FitsSlotEquipTarget(void *, int, int);
extern void Ov002_StartSlotSelection(int, int,
				     int (*filter_fn)(void *, int, int));
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AddTarget(struct Self *, int, int);
extern int Ov002_AskFromFourOptions(int, int, int, int, int, u32);
extern void Ov002_RequestShowSelection(int, int, int);
int Ov002_Choose7Completed(struct Self *self, void *arg1) {
    if (gOv002_PlayerTypes[self->side] == 1) {
        Ov002_AiChooseEffectTarget(self, arg1, 0x10d3);
        Ov002_AppendEffectChoice((struct S0223dad0 *)self, 1);
        return 1;
    }
    switch (gOv002_Chain.state) {
    case 0:
        Ov002_ShowPrompt(self->side, 0x65);
        Ov002_StartSlotSelection(self->side, self->id, fit_Ov002_FitsSlotEquipTarget);
        gOv002_Chain.state++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget(self, gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            gOv002_Chain.state++;
            return 0;
        }
        gOv002_Chain.state--;
        return 0;
    case 2:
        Ov002_AskFromFourOptions(0x7f, 0x198, 0x199, 0, 0, 0xf);
        gOv002_Chain.state++;
        return 0;
    case 3:
        Ov002_AppendEffectChoice((struct S0223dad0 *)self, (u16)(gOv002_Duel.dialogResult + 1));
        Ov002_RequestShowSelection(1 - self->side, self->id, gOv002_Duel.dialogResult);
        return 1;
    }
    return 0;
}

#include "adapter.h"
GX_RECORDS(Ov002_Choose7Completed, 0)
