#include "camera_math.h"
#include "object_draw.h"
#include "camera_ports.h"
#include <string.h>
extern void Object3d_SetIdentityMatrix(int *);
struct El02010f84 gObject3dViews[2];

_Static_assert(offsetof(Camera, normal) == 48 && offsetof(Camera, fa8) == 0xa8 &&
                   offsetof(Camera, fac) == 0xb0 && offsetof(Camera, fb0) == 0xb8 &&
                   offsetof(Camera, fb4) == 0xc0 && sizeof(Camera) == 0xc8,
               "camera callback layout");

int Object3d_SetOrthographicView(Camera *self) {
    int buf[16];

    if (self->fac != 0) {
        self->fac(self);
    }
    G3i_OrthoW_(-0x70000, 0x70000, -0x80000, 0x80000, -0x400000, 0x400000, 0x400000, 1, buf);
    self->view.m[0] = buf[0];
    self->view.m[1] = buf[1];
    self->view.m[2] = buf[2];
    self->view.m[3] = buf[4];
    self->view.m[4] = buf[5];
    self->view.m[5] = buf[6];
    self->view.m[6] = buf[8];
    self->view.m[7] = buf[9];
    self->view.m[8] = buf[10];
    self->view.m[9] = buf[12];
    self->view.m[10] = buf[13];
    self->view.m[11] = buf[14];
    Object3d_CopyMatrix(&self->view, &self->normal);
    return 1;
}
Camera *Object3d_InitView(int mode, int idx) {
    Camera *rec;

    if (idx < 0 || idx >= 2) {
        return 0;
    }

    rec = &gObject3dViews[idx];
    rec->fa8 = 1;
    Object3d_SetIdentityMatrix(rec->view.m);
    Object3d_SetIdentityMatrix(rec->normal.m);

    rec->f60 = 0;
    rec->f64 = 0;
    rec->f68 = 0xa000;
    rec->f6c = 0;
    rec->f70 = 0;
    rec->f74 = 0;
    rec->f78 = 0;
    rec->f7c = 0x1000;
    rec->f80 = 0;
    rec->f90 = 0;

    switch (mode) {
    case 0:
        rec->f9c = 0x7500;
        rec->h94 = 0;
        rec->h96 = 0;
        rec->h98 = 0;
        rec->h9a = 0x8000;
        rec->f84 = 0;
        rec->f88 = 0;
        rec->f8c = 0;
        rec->f60 = 0;
        rec->f64 = 0;
        rec->f68 = 0x8fb2;
        rec->f6c = 0;
        rec->f70 = 0;
        rec->f74 = 0;
        rec->fa0 = 0x41c80000;
        rec->fb4 = 0;
        rec->fac = 0;
        rec->fb0 = 0;
        break;
    case 1:
        rec->fb4 = 1;
        rec->fac = 0;
        rec->fb0 = Object3d_SetOrthographicView;
        break;
    default:
        break;
    }

    return rec;
}
Camera *Object3d_GetView(int i) {
    if (i < 0 || i >= 2)
        return 0;
    return &gObject3dViews[i];
}
