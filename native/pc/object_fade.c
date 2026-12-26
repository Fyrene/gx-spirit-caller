#include "object_draw.h"
extern unsigned char host_io[8192];
extern void func_0208e2f4(volatile unsigned short *, int, int);
FadeState data_02186a58;
void Object3d_UpdateFade(void) {
    FadeState *p = &data_02186a58;
    int duration;
    int start;
    float ratio;
    if (p->active == 0)
        return;
    duration = p->duration;
    p->elapsed++;
    if (p->elapsed >= duration) {
        p->active = 0;
        p->value = p->end;
    } else {
        ratio = (float)p->elapsed / (float)duration;
        start = p->start;
        p->value = start + (int)(ratio * (float)(p->end - start));
    }
    func_0208e2f4((volatile unsigned short *)(host_io + 0x50), 3, p->value);
}
