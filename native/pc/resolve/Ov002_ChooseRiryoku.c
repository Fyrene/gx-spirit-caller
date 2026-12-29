typedef unsigned short u16;
struct Self { u16 id; u16 player:1; u16 rest:15; };
extern int gOv002_Chain[];
extern int gOv002_PlayerTypes[];
extern int data_ov002_022d016c[];
extern int Ov002_CountFittingSlots(void *self);
extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_AiChooseEffectTarget(struct Self *self, void *other, int id);
extern void Ov002_StartSlotSelection(int arg0, int arg1,
				     int (*arg2)(void *, int, int));
extern int Ov002_FitsUnchosenSlot(void *arg0, int arg1, int arg2);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AddTarget(struct Self *self, int side, int slot);
int Ov002_ChooseRiryoku(struct Self *self, void *other) {
    switch (gOv002_Chain[0x16e]) {
    case 0:
        if (Ov002_CountFittingSlots(self) < 2) return 1;
        Ov002_ShowPrompt(self->player, 0x92);
        if (gOv002_PlayerTypes[self->player] == 1) {
            Ov002_AiChooseEffectTarget(self, other, self->id);
            gOv002_Chain[0x16e] += 2;
            return 0;
        }
        Ov002_StartSlotSelection(self->player, self->id, Ov002_FitsUnchosenSlot);
        gOv002_Chain[0x16e]++;
        return 0;
    case 2:
        Ov002_ShowPrompt(self->player, 0x93);
        Ov002_StartSlotSelection(self->player, self->id, Ov002_FitsUnchosenSlot);
        gOv002_Chain[0x16e]++;
        return 0;
    case 1:
    case 3:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self, data_ov002_022d016c[0x35c], data_ov002_022d016c[0x35d] + data_ov002_022d016c[0x35e]);
            gOv002_Chain[0x16e]++;
            return 0;
        }
        gOv002_Chain[0x16e]--;
        return 0;
    default:
        return 1;
    }
}

#include "adapter.h"
GX_RECORDS(Ov002_ChooseRiryoku, 0)
