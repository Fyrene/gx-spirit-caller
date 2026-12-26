#include "game/ov002_duel.h"

struct Self { u16 id; u16 player:1; u16 rest:15; };
struct node;
struct Target;
struct State { char pad[0x5b8]; int state; };
extern struct State data_ov002_022ce288;
extern int data_ov002_022cd744[];

#include "dialog_text.h"
#include "request/request.h"
#include "links/slot_selection.h"
#include "duel_card_tables.h"
#include "prompt_text.h"
extern void func_ov002_021ae400(int a, int b);
extern void Ov002_AddTarget(struct Target *self, int side, int slot);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int func_ov002_022410f0(void *self, int a1, int a2);
extern PcFit Ov002_EffectFitsSlot;
extern int Ov002_CountFittingSlots(void *self);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern int Ov002_IsTargetPicked(void);
int Ov002_ChooseTailorOfTheFickle(struct Self *self) {
    char buf[0x100];
    int side, slot, i;
    int packed; int low, high; u16 v16;
    switch (data_ov002_022ce288.state) {
    case 0:
        if (!Ov002_CountFittingSlots(self)) return 1;
        func_ov002_021ae400(self->player, 0x8b);
        Ov002_StartSlotSelection(self->player, self->id, Ov002_EffectFitsSlot);
        data_ov002_022ce288.state++;
        return 0;
    case 2:
        if (!Ov002_CountSlotsWhere(self, func_ov002_022410f0)) return 1;
        if (data_ov002_022cd744[self->player] == 1) {
            side = (unsigned char)Ov002_GetTargetSlot((struct node *)self, 0) ^ 1;
            for (i = 0; i < 2; i++, side ^= 1) {
                for (slot = 0; slot <= 4; slot++) {
                    if (func_ov002_022410f0(self, side, slot)) {
                        Ov002_AddTarget((struct Target *)self, side, slot);
                        return 1;
                    }
                }
            }
            return 1;
        } else {
            packed = Ov002_GetTargetSlot((struct node *)self, 0);
            low = (unsigned char)packed;
            v16 = (u16)packed;
            high = (v16 >> 8) & 0xff;
            pc_expand_text(buf, DialogText_Get(0x8c), "%s", Card_GetName(data_ov002_022cf16c.players[low & 1].slots[high].card.id));
            pc_request_text(self->player, buf);
            Ov002_StartSlotSelection(self->player, self->id, func_ov002_022410f0);
            data_ov002_022ce288.state++;
            return 0;
        }
    case 1:
    case 3:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget((struct Target *)self, data_ov002_022cf16c.selectedPlayer, data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex);
            data_ov002_022ce288.state++;
            return 0;
        } else {
            data_ov002_022ce288.state--;
            return 0;
        }
        return 0;
    default: return 1;
    }
}

#include "adapter.h"
GX_TRIGGER(Ov002_ChooseTailorOfTheFickle)
