#include "game/ov002_duel.h"

struct S0223f684 { u16 f0; u16 bit0:1; u16 b1_13:13; u16 bit14:1; u16 b15:1; };
struct Command {
    u16 id;
    u16 side:1; u16 slot:5; u16 pad1:10;
    u16 pad2:6; u16 value:9; u16 pad3:1;
};

extern int Ov002_ChooseFieldTarget(struct S0223f684 *self, void *arg1);
int Ov002_ChooseFieldTargetIfSourcePresent(struct S0223f684 *self, void *arg1) {
    struct Command *cmd = (struct Command *)self;
    Ov002Slot *slot = &gOv002_Duel.players[cmd->side & 1].slots[cmd->slot];
    if (cmd->value != (slot->card.index * 2 + slot->card.player)) return 1;
    return Ov002_ChooseFieldTarget(self, arg1);
}

#include "adapter.h"
GX_RECORDS(Ov002_ChooseFieldTargetIfSourcePresent, 0)
