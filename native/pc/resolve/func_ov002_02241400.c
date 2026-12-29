#include "game/ov002_duel.h"

struct Self { u16 id; u16 player:1; u16 slot:5; u16 rest:10; };
struct State { char pad[0x5b8]; int state; };
struct S0223dad0;
extern struct State gOv002_Chain;

extern void Ov002_QueueSetSlotCounter(int flag, int arg1, int arg2);
extern void Ov002_AppendEffectChoice(struct S0223dad0 *self, unsigned short val);
extern void Ov002_RequestCardPromptWithValue(int arg0, int arg1, int arg2);
extern void Ov002_RequestMonsterType(int arg0, int arg1);
int Ov002_ChooseMonsterType(struct Self *self, int unused1) {
    (void)unused1;
    switch (gOv002_Chain.state) {
    case 0:
        Ov002_RequestMonsterType(self->player, self->id);
        gOv002_Chain.state++;
        return 0;
    case 1:
        Ov002_QueueSetSlotCounter(self->player, self->slot, gOv002_Duel.replyValues[0]);
        Ov002_AppendEffectChoice((struct S0223dad0 *)self, gOv002_Duel.replyValues[0]);
        gOv002_Chain.state++;
        return 0;
    case 2:
        Ov002_RequestCardPromptWithValue(1-self->player, 0x1357, gOv002_Duel.replyValues[0]);
        gOv002_Chain.state++;
        return 0;
    default: return 1;
    }
}

#include "adapter.h"
GX_CONTEXT_FLAG(Ov002_ChooseMonsterType)
