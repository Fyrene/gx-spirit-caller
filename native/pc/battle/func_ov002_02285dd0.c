#include "ai.h"
/* func_ov002_02285dd0: C-42 — 2-helper sequence preserving (self, arg1). */

extern void func_ov002_0228387c(int self);
extern int func_ov002_02284b3c(int self, int arg1);

int func_ov002_02285dd0(int self, int arg1) {
    func_ov002_0228387c(self);
    return func_ov002_02284b3c(self, arg1);
}
