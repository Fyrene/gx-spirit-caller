#include "game/ov002_duel.h"

struct S0223dad0 {
    u16 id;
    u16 side:1;
    u16 rest:15;
    u16 pad;
    u16 lo:8;
    u16 hi:8;
    u16 arr[1];
};
struct Ov002Self;
struct State { char pad[0x5b8]; int state; };
extern struct State gOv002_Chain;

extern int Ov002_FitsUnusedOpponentMonsterZone(void *self, int player, int idx);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_StartKind10SlotSelection(int a, int b, int (*c)(void *, int, int));
extern void Ov002_StartSlotSelection(int arg0, int arg1,
				     int (*arg2)(void *, int, int));
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowTargetZone(int arg0, int arg1);
extern void Ov002_AppendEffectChoice(struct S0223dad0 *self, unsigned short val);
int Ov002_ChooseOjamaKing(struct S0223dad0 *self) {
    int a, b;
    switch (gOv002_Chain.state) {
    case 0:
        if (Ov002_CountSlotsWhere(self, Ov002_FitsUnusedOpponentMonsterZone) == 0)
            return -1;
        Ov002_ShowPrompt(self->side, 0x9b);
        Ov002_StartKind10SlotSelection(self->side, self->id, Ov002_FitsUnusedOpponentMonsterZone);
        gOv002_Chain.state++;
        return 0;
    case 2:
    case 4:
        Ov002_StartSlotSelection(self->side, self->id, Ov002_FitsUnusedOpponentMonsterZone);
        gOv002_Chain.state++;
        return 0;
    case 1:
    case 3:
    case 5:
        if (Ov002_IsTargetPicked() != 0) {
            a = gOv002_Duel.selectedPlayer;
            b = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
            Ov002_QueueShowTargetZone(a, b);
            Ov002_AppendEffectChoice(self, (u16)((unsigned char)a | ((unsigned char)b << 8)));
            if (Ov002_CountSlotsWhere(self, Ov002_FitsUnusedOpponentMonsterZone) == 0)
                return 1;
            gOv002_Chain.state++;
            return 0;
        }
        if (self->hi != 0)
            return 1;
        gOv002_Chain.state--;
        return 0;
    }
    return 1;
}

#include "adapter.h"
GX_TRIGGER(Ov002_ChooseOjamaKing)
