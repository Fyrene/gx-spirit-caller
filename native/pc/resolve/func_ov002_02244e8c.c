typedef struct {
    unsigned short f_0;
    unsigned short bit0 : 1;
    unsigned short rest : 15;
} Self;

struct CE288 {
    char pad[0x5b8];
    int f_5b8;
};

extern struct CE288 gOv002_Chain;
extern char data_ov002_022d016c[];

extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_QueueShowTargetZone(int a, int b);
struct S0223dad0;
extern void Ov002_AppendEffectChoice(struct S0223dad0 *self, unsigned short val);
extern int Ov002_FitsZoneBesideFirstTarget(void *arg0, int arg1, int arg2);
extern int Ov002_ChoosePlayerFieldTarget(Self *self, void *arg1);
extern void Ov002_StartSlotSelection(int arg0, int arg1,
				     int (*arg2)(void *, int, int));
extern int Ov002_IsTargetPicked(void);

int Ov002_ChooseTargetThenAdjacentZone(Self *self, void *arg1) {
    switch (gOv002_Chain.f_5b8) {
    case 0:
    case 1:
        if (Ov002_ChoosePlayerFieldTarget(self, arg1) != 0) gOv002_Chain.f_5b8 = 10;
        return 0;
    case 10:
        Ov002_ShowPrompt(self->bit0, 0x145);
        Ov002_StartSlotSelection(self->bit0, self->f_0, Ov002_FitsZoneBesideFirstTarget);
        gOv002_Chain.f_5b8 = gOv002_Chain.f_5b8 + 1;
        return 0;
    case 11:
        if (Ov002_IsTargetPicked() != 0) {
            int d74 = *(int *)(data_ov002_022d016c + 0xd74);
            int d78 = *(int *)(data_ov002_022d016c + 0xd78);
            unsigned int d70 = *(unsigned int *)(data_ov002_022d016c + 0xd70);
            unsigned int s = d74 + d78;
            Ov002_QueueShowTargetZone(d70, s);
            Ov002_AppendEffectChoice((struct S0223dad0 *)self, (unsigned short)((unsigned char)d70 | ((unsigned char)s << 8))
            /* x */);
            gOv002_Chain.f_5b8 = gOv002_Chain.f_5b8 + 1;
            return 0;
        }
        gOv002_Chain.f_5b8 = gOv002_Chain.f_5b8 - 1;
        return 0;
    }
    return 1;
}




#include "adapter.h"
GX_RECORDS(Ov002_ChooseTargetThenAdjacentZone, 0)
