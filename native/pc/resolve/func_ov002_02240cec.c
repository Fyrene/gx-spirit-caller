#include "game/ov002_duel.h"

struct SelfDE04 { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5b8]; int state; int counter; };
extern struct State gOv002_Chain;

extern int Ov002_CountListableCards(int player, int arg1, int arg2);
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_OpenCardList(int player, int phase, int card, int arg);
extern u32 *Ov002_GetListCardByOrder(int id);
extern void Ov002_AddListTarget(struct SelfDE04 *self, int arg1, int arg2, int arg3);
int Ov002_ChooseGraveRemovalTargets(struct SelfDE04 *self) {
    int phase = 0;
    int i;
    struct Bits { u32 low:13; u32 side:1; u32 gap:8; u32 slot:8; u32 rest:2; } *value;
    switch (self->id) {
    case 0x12ed: case 0x1480: phase = 2; break;
    case 0x12f9: case 0x1996: phase = 5; break;
    case 0x1515: case 0x1b44: phase = 1; break;
    case 0x183c: phase = 3; break;
    }
    switch (gOv002_Chain.state) {
    case 0:
        if (Ov002_CountListableCards(self->side, self->id, 0) == 0) return 1;
        gOv002_Duel.dialogResult = 1;
        gOv002_Chain.state++;
        return 0;
    case 1:
        if (gOv002_Duel.dialogResult == 0) return 1;
        gOv002_Chain.counter = 0;
        Ov002_ShowPrompt(self->side, 0x56);
        gOv002_Chain.state++;
        return 0;
    case 2:
        Ov002_OpenCardList(self->side, (phase < 32 ? phase : 32) + 0x27, self->id, 0);
        gOv002_Chain.state++;
        return 0;
    case 3:
        for (i = 0; i < gOv002_Duel.dialogResult; i++) {
            value = (struct Bits *)Ov002_GetListCardByOrder(i + 1);
            Ov002_AddListTarget(self, value->side, 14, value->slot * 2 + value->side);
        }
        return 1;
    }
    return 1;
}

#include "adapter.h"
GX_TRIGGER(Ov002_ChooseGraveRemovalTargets)
