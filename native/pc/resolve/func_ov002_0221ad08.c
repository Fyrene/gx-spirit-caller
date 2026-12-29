#include "game/ov002_duel.h"

struct Self {
 u16 id;
 u16 side:1; u16 index:5; u16 rest2:10;
 u16 rest4:6; u16 value:9; u16 pad4:1;
 char pad6[14];
 u32 rest14:9; u32 flag:1; u32 field:4; u32 tail:18;
};

extern int Ov002_RunCanActivateTest(void *card, void *previous);
extern int Ov002_DestroySlot(void *arg0, int arg1, int arg2);
int Ov002_ResolveDestroyOnActivationRecheck(struct Self *self, void *arg1) {
 Ov002CardWord *slot = &gOv002_Duel.players[self->side & 1].slots[self->index].card;
 if (self->value != slot->player + (slot->index << 1)) return 0;
 if (gOv002_Duel.players[self->side & 1].slots[self->index].active == 0) return 0;
 if (Ov002_RunCanActivateTest(self, arg1) == 0) return 0;
 Ov002_DestroySlot(self, self->flag, self->field);
 return 0;
}

#include "adapter.h"

GX_RECORDS(Ov002_ResolveDestroyOnActivationRecheck, 0)
