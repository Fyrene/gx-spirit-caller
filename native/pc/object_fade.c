#include "object_draw.h"
extern unsigned char host_io[8192];
extern void G2x_SetPlaneBrightness(volatile unsigned short *, int, int);
FadeState gObject3dFade;
void Object3d_UpdateFade(void) {
    FadeState *p = &gObject3dFade;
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
    G2x_SetPlaneBrightness((volatile unsigned short *)(host_io + 0x50), 3, p->value);
}
