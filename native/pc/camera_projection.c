#include "camera_ports.h"
#include "script_camera.h"
#include "script_providers.h"
#include "object_draw.h"
#include <string.h>

#include "camera_math.h"
#include <nitro/fx_div.h>

typedef long long s64;
/* These wrappers leave the hardware division result in r0 and r0/r1. */
extern int func_0208bfa8(int unused0, int unused1);
extern s64 FX_GetDivResultFx64c(void);
extern s64 _ll_sdiv(s64 numerator, s64 denominator);
void G3i_PerspectiveW_(int a, int b, int aspect, int nearz, int farz, int scale, int load, int *out) {
    int cot, x, y, z;
    s64 q;
    int words[16], *port;
    int nf;
    cot = func_0208bfa8(b, a);
    if (scale != 0x1000)
        cot = (cot * scale) / 0x1000;
    FX_DivAsync(cot, aspect);
    if (load) {
        port = words;
    }
    if (out) {
        out[1] = 0;
        out[2] = 0;
        out[3] = 0;
        out[4] = 0;
        out[6] = 0;
        out[7] = 0;
        out[8] = 0;
        out[9] = 0;
        out[11] = -scale;
        out[12] = 0;
        out[13] = 0;
        out[15] = 0;
    }
    x = FX_GetDivResult();
    FX_InvAsync((unsigned)(nearz - farz));
    if (load) {
        *port++ = x;
        *port++ = 0;
        *port++ = 0;
        *port++ = 0;
        *port++ = 0;
        *port++ = cot;
        *port++ = 0;
        *port++ = 0;
        *port++ = 0;
        *port++ = 0;
    }
    if (out) {
        out[0] = x;
        out[5] = cot;
    }
    q = FX_GetDivResultFx64c();
    if (scale != 0x1000)
        q = _ll_sdiv(q * scale, 0x1000);
    nf = (int)(((s64)nearz * 2 * farz + 0x800) >> 12);
    y = (q * (farz + nearz) + 0x80000000LL) >> 32;
    z = (q * nf + 0x80000000LL) >> 32;
    if (load) {
        *port++ = y;
        *port++ = -scale;
        *port++ = 0;
        *port++ = 0;
        *port++ = z;
        *port++ = 0;
    }
    if (out) {
        out[10] = y;
        out[14] = z;
    }
    if (load)
        camera_load(0, words, port - words);
}
extern unsigned char host_io[8192];
extern struct M43 data_02186b00;
extern void func_0208b300(int *, int *);
/* 02023a68. Keep the source vectors in script units. Signed shifts in
 * the original temporarily convert them to the geometry unit's Q12. */
static struct Vec translated(PcMotionVector v, PcMotionVector shift) {
    return (struct Vec){(int)(((unsigned)v.x + shift.x) << 4), (int)(((unsigned)v.y + shift.y) << 4),
                        (int)(((unsigned)v.z + shift.z) << 4)};
}
int func_02023a68(void *entry) {
    PcCameraScript *p = entry;
    if (!p->active)
        return 1;
    struct Vec eye = translated(p->eye, p->offset), target = translated(p->target, p->offset);
    struct Vec up = {p->up.x, p->up.y, p->up.z};
    Mtx m;
    G3i_LookAt_(&eye, &up, &target, 1, m.m);
    Camera *s = func_02011098(0);
    s->view = s->normal = m;
    s->f60 = eye.x;
    s->f64 = eye.y;
    s->f68 = eye.z;
    s->f6c = target.x;
    s->f70 = target.y;
    s->f74 = target.z;
    s->f78 = up.x;
    s->f7c = up.y;
    s->f80 = up.z;
    float angle = 30.0f;
    memcpy(&s->fa0, &angle, sizeof angle);
    func_02011098(1);
    struct M43 t;
    memcpy(t.m, m.m, sizeof t.m);
    t.m[9] = t.m[10] = t.m[11] = 0;
    func_0208b300(t.m, t.m);
    func_02023214(t.m);
    data_02186b00 = t;
    camera_identity(0);
    G3i_PerspectiveW_(0x800, 0xddb, 0x1555, 0x100, 0x800000, 0x1000, 1, 0);
    camera_identity(3);
    unsigned mode = 3;
    memcpy(host_io + 0x440, &mode, 4);
    memset(host_io + 0x454, 0, 4);
    return 1;
}
