#include "game/ov002_duel.h"
struct S {
    char pad[0x5d8];
    int f;
};
extern struct S data_ov002_022ce288;

extern void func_ov002_022583b4(int a, int b, void *c);
extern void func_ov002_02254a2c(int a);
extern void func_ov002_021e3354(unsigned int a, unsigned int b, int c);
extern void func_ov002_021e311c(unsigned int a, unsigned int b);

void func_ov002_022582b4(int arg) {
    if ((u32)data_ov002_022cf16c.selectedId == 0xfee) {
        func_ov002_022583b4(1, 0, 0);
        return;
    }
    data_ov002_022ce288.f = 1;
    func_ov002_02254a2c(data_ov002_022cf16c.selectedPlayer);
    if (arg != 0) {
        func_ov002_021e3354((((u32)data_ov002_022cf16c.selectedPlayer << 31) & 0x80000000) | 0x4e0000 |
                                ((u32)data_ov002_022cf16c.selectedId & 0xffff),
                            (u32)data_ov002_022cf16c.selectedCopy & 0xffff, arg);
    } else {
        func_ov002_021e311c((((u32)data_ov002_022cf16c.selectedPlayer << 31) & 0x80000000) | 0x4e0000 |
                                ((u32)data_ov002_022cf16c.selectedId & 0xffff),
                            (u32)data_ov002_022cf16c.selectedCopy & 0xffff);
    }
    data_ov002_022cf16c.selectionDone = 0;
}
