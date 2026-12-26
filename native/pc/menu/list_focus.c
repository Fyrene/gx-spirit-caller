#include "menu.h"
extern void func_ov002_022aeb60(void *);
extern unsigned short data_ov002_022d1a9c[];

void func_ov002_022ac2fc(PcMenu *menu, int kind) {
    pc_open_list(menu, kind);
    func_ov002_022aeb60(data_ov002_022d1a9c);
}
