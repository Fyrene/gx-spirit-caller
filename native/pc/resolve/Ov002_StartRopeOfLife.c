typedef unsigned short u16;
struct Obj {
    u16 card;
    struct { u16 side:1; u16 rest:15; } flags;
    u16 f4;
    struct { u16 low:8; u16 count:8; } f6;
    u16 entries[8];
};
_Static_assert(sizeof(struct Obj) == 24, "EUR chain record");
_Noreturn void pc_bad_target(const char *field, unsigned value);
struct State { char pad[0x5b4]; int step; };
struct Packed { unsigned int lo:13; unsigned int flag:1; unsigned int mid:8; unsigned int value:8; unsigned int top:2; };
extern struct State data_ov002_022ce288;
extern char data_ov002_022cf178[];
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern void func_ov002_021d7a1c(int arg0, int arg1);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void *func_ov002_021afb90(int i);
extern int func_ov002_021afbc4(void);
int Ov002_StartRopeOfLife(struct Obj *self) {
    int i;
    switch (data_ov002_022ce288.step) {
    case 0:
        func_ov002_021e2b3c();
        data_ov002_022ce288.step++;
        return 0;
    case 1: {
        int side = self->flags.side;
        if (*(int *)(data_ov002_022cf178 + (side & 1) * 0x868) != 0) {
            func_ov002_021d7a1c(side, 0);
            return 0;
        }
        func_ov002_021e2c5c();
        data_ov002_022ce288.step++;
        return 0;
    }
    case 2:
        Ov002_ListCards(self->flags.side, self->card, 0);
        for (i = 0; i < func_ov002_021afbc4(); i++) {
            if (i >= 8) pc_bad_target("Rope of Life copy", i);
            struct Packed *p1 = func_ov002_021afb90(i);
            struct Packed *p2 = func_ov002_021afb90(i);
            self->entries[i] = p2->value * 2 + p1->flag;
        }
        self->f6.count = (u16)func_ov002_021afbc4();
        break;
    }
    return 1;
}

#include "adapter.h"
GX_TRIGGER(Ov002_StartRopeOfLife)
