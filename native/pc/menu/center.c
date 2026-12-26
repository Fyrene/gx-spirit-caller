#include "menu.h"
extern void func_ov002_0229f2f8(void *self, int *out1, int *out0);

void func_ov002_0229f354(PcMenuPoint *out, PcMenuButton *self) {
    PcMenuPoint tmp;
    int local1, local0;
    func_ov002_0229f2f8(self, &local1, &local0);
    tmp.x = self->x * 8 + local1 / 2;
    tmp.y = self->y * 8 + local0 / 2;
    *out = tmp;
}
