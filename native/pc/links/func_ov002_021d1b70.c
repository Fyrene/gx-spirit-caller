#include "command_queue.h"
extern PcCommandQueue data_ov002_022ce950;
extern void func_ov002_0229cd50(void);
extern int func_ov002_0229cd54(void);
extern void func_ov002_0229cd4c(void);
#include "record.h"

void func_ov002_021d1b70(void) {
    u16 f2 = data_ov002_022ce950.current.kind;
    func_ov002_0229cd50();
    if (func_ov002_0229cd54() != 0)
        goto shared;
    for (;;) {
        struct Rec4x16 *p;
        func_ov002_0229cd4c();
        p = func_ov002_0229cd44();
        if (p->f0 == 0x63) {
            p = func_ov002_0229cd44();
            if (f2 == p->f1) {
                data_ov002_022ce950.active = 0;
                return;
            }
        }
        if (func_ov002_0229cd54() != 0)
            break;
    }
shared:
    func_ov002_0229cd50();
    data_ov002_022ce950.active = 0;
}
