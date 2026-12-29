typedef unsigned short u16;
typedef unsigned char u8;
struct Self { u16 id; u16 side:1; u16 rest:15; char pad[8]; u16 result; };
struct node;
struct State { char pad[0x5b8]; int state; };
extern struct State gOv002_Chain;
extern int gOv002_PlayerTypes[];
extern int Ov002_CountFittingSlots(void *self);
extern int Ov002_AiChooseEffectTarget(struct Self *self, void *arg1, int arg2);
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_StartSlotSelection(int arg0, int arg1,
				     int (*arg2)(void *, int, int));
extern int Ov002_EffectFitsSlot(void *a0, int a1, int a2);
extern void Ov002_AddTarget(struct Self *self, int side, int slot);
extern int Ov002_ChoosePlayerFieldTarget(struct Self *self, void *arg1);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_GetSlotCardId(int side, int slot);
int Ov002_ChooseFieldTargetAndSaveId(struct Self *self, void *arg1) {
    int side, slot;
    int pair;
    switch (gOv002_Chain.state) {
    case 0:
        if (Ov002_CountFittingSlots(self) > 1) {
            if (gOv002_PlayerTypes[self->side] == 1) {
                Ov002_AiChooseEffectTarget(self, arg1, 0);
                gOv002_Chain.state = 2;
            } else {
                Ov002_ShowPrompt(self->side, 0x10f);
                Ov002_StartSlotSelection(self->side, self->id,
                                         Ov002_EffectFitsSlot);
                gOv002_Chain.state++;
            }
        } else {
            for (side = 0; side < 2; side++) {
                for (slot = 0; slot <= 4; slot++) {
                    if (Ov002_EffectFitsSlot(self, side, slot) != 0) {
                        Ov002_AddTarget(self, side, slot);
                        gOv002_Chain.state = 2;
                        return 0;
                    }
                }
            }
        }
        return 0;
    case 1:
        if (Ov002_ChoosePlayerFieldTarget(self, arg1) != 0) gOv002_Chain.state++;
        return 0;
    case 2:
        pair = Ov002_GetTargetSlot((struct node *)self, 0);
        self->result = Ov002_GetSlotCardId((u8)pair, (u8)((u16)pair >> 8));
        return 1;
    }
    return 0;
}


#include "adapter.h"
GX_RECORDS(Ov002_ChooseFieldTargetAndSaveId, 0)
