typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 pad0;
    u16 bit : 1;
} Arg;

extern struct { char pad[0x5b4]; int state; } data_ov002_022ce288;
extern int data_ov002_022cd744[];
#include "request/request.h"

extern void func_ov002_021ae400(int a, int b);
extern void func_ov002_021d7c40(int a, int b);
extern int func_ov002_022107b4(int a, int b, int c);
extern void func_ov002_022592ec(int reference);
extern int Ov002_IsTargetPicked(void);

int func_ov002_021f8d10(Arg *arg)
{
    switch (data_ov002_022ce288.state) {
    case 0: {
        func_ov002_021ae400(arg->bit, 0x3a);
        if (data_ov002_022cd744[arg->bit] == 1) {
            Ov002_AiPickTarget(arg->bit, 2, func_ov002_022107b4);
        } else {
            func_ov002_022592ec(pc_request_reference(func_ov002_022107b4));
        }
        data_ov002_022ce288.state++;
        return 0;
    }
    case 1:
        if (Ov002_IsTargetPicked() != 0) {
            func_ov002_021d7c40(data_ov002_022cf16c.selectedPlayer, data_ov002_022cf16c.selectedIndex);
            return 1;
        }
        data_ov002_022ce288.state--;
        return 0;
    default:
        return 0;
    }
}

#include "adapter.h"
GX_TRIGGER(func_ov002_021f8d10)
