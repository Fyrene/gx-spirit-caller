#include "menu.h"
extern void Ov002_GetDialogButtonSize(void *self, int *out1, int *out0);

void Ov002_GetDialogButtonCentre(PcMenuPoint *out, PcMenuButton *self) {
    PcMenuPoint tmp;
    int local1, local0;
    Ov002_GetDialogButtonSize(self, &local1, &local0);
    tmp.x = self->x * 8 + local1 / 2;
    tmp.y = self->y * 8 + local0 / 2;
    *out = tmp;
}
