/* Ov002_ChooseEquipTarget: gate on self->f_2 bits[13:12]==2 -> return 1; else
 * check a per-bit0 flag table (gOv002_PlayerTypes): if set, forward
 * (self,arg1,0x10d3) to Ov002_AiChooseEffectTarget; else if
 * gOv002_Chain.f_5b8 != 0, tail-call Ov002_ChoosePlayerFieldTarget(self);
 * else run a first-time setup sequence and bump gOv002_Chain.f_5b8.
 */
typedef struct {
    unsigned short f_0;
    unsigned short bit0 : 1;
    unsigned short _pad1 : 11;
    unsigned short hibits : 2;
    unsigned short _pad2 : 2;
} Self;

struct CE288 {
    char pad[0x5b8];
    int f_5b8;
};

#define BIT0(x) (((unsigned)((x) << 31)) >> 31)

extern int gOv002_PlayerTypes[];
extern struct CE288 gOv002_Chain;

extern int Ov002_AiChooseEffectTarget(Self *self, void *arg1, int arg2);
extern int Ov002_CountFittingSlots(Self *);
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_StartSlotSelection(int a, int b, int (*c)(void *, int, int));
extern int Ov002_ChoosePlayerFieldTarget(Self *self, void *arg1);
extern int Ov002_EffectFitsSlot(void *a0, int a1, int a2);

int Ov002_ChooseEquipTarget(Self *self, void *arg1) {
    if (self->hibits == 2) {
        return 1;
    }
    if (gOv002_PlayerTypes[self->bit0] == 1) {
        return Ov002_AiChooseEffectTarget(self, arg1, 0x10d3);
    }
    if (gOv002_Chain.f_5b8 != 0) {
        goto ret_0223f5b4;
    }
    if (Ov002_CountFittingSlots(self) == 0) {
        return 1;
    }
    Ov002_ShowPrompt(self->bit0, 0x65);
    Ov002_StartSlotSelection(self->bit0, 0x10d3, Ov002_EffectFitsSlot);
    gOv002_Chain.f_5b8++;
    return 0;

ret_0223f5b4:
    return Ov002_ChoosePlayerFieldTarget(self, arg1);
}

#include "adapter.h"
GX_RECORDS(Ov002_ChooseEquipTarget, 0)
