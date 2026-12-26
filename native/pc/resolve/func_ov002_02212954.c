#include "game/ov002_duel.h"

struct Hdr {
    u16 w0;
    u16 b0 : 1;
    u16 mid : 15;
    u16 p0 : 2;
    u16 b2 : 1;
    u16 rest : 13;
};

extern s32 data_ov002_022cd744[];
extern s32 data_ov002_022ce288[];

extern int Ov002_AskYesNo(s32 a);
extern void Ov002_QueueMoveCopyHandToDeck(s32 a, s32 b, s32 c);
extern int pc_request_reference(int (*)(int, int, int));
extern int func_ov002_0221292c(int, int, int);
extern void func_ov002_022592ec(int);
extern s32 Ov002_IsTargetPicked(void);

s32 func_ov002_02212954(struct Hdr *arg)
{
    if (arg->b2) {
        return 0;
    }
    if (data_ov002_022cd744[arg->b0] == 1) {
        return 0;
    }
    switch (data_ov002_022ce288[0x5a8 / 4]) {
    case 0x80:
        if (data_ov002_022cf16c.players[arg->b0 & 1].handCount == 0) {
            return 0;
        }
        Ov002_AskYesNo(0x1e);
        return 0x7f;
    case 0x7f:
        if (data_ov002_022cf16c.dialogResult == 0) {
            return 0;
        }
        func_ov002_022592ec(pc_request_reference(func_ov002_0221292c));
        return 0x7e;
    case 0x7e:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_QueueMoveCopyHandToDeck(arg->b0, data_ov002_022cf16c.selectedIndex, 0);
        }
        return 0x80;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(func_ov002_02212954)
