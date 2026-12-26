#include "object_draw.h"
#include "camera_ports.h"
extern unsigned char host_io[8192];
struct M43 data_02186b00;
void Object3d_Draw(void) {
    unsigned group;
    int i;
    Camera *cam;
    Context *o;
    Mtx a, b, tmp, baseA, baseB;
    func_02011098(0);
    Object3d_UpdateFade();
    gObject3dState.field = 0;
    for (group = 0; group < 2; group++) {
        cam = func_02011098(group);
        if (cam->fa8) {
            if (cam->fb0)
                cam->fb0(cam);
            *(volatile int *)(host_io + 0x440) = 3;
            camera_identity(3);
            *(volatile int *)(host_io + 0x440) = 2;
            func_02011178(&cam->view, &baseA);
            func_02011178(&cam->normal, &baseB);
            for (i = 0; i < gObject3dState.count; i++) {
                o = &gObject3dState.objects[i];
                if (o->f7c.mode == group && (!o->parent || !o->parent->active) && !o->active && o->on &&
                    o->live) {
                    func_02011178(&baseA, &a);
                    func_02011178(&baseB, &b);
                    if (o->x || o->y || o->z) {
                        func_020115e0((mtx33_t *)&tmp, o->x, o->y, o->z);
                        func_020111e4(&a, &tmp, &a);
                    }
                    if (o->f7c.b25)
                        MTX_Concat43(&data_02186b00, (struct M43 *)&a, (struct M43 *)&a);
                    if (o->material.b12) {
                        if (o->rx) {
                            func_02011620(tmp.m, o->rx);
                            func_020111e4(&a, &tmp, &a);
                            func_020111e4(&b, &tmp, &b);
                        }
                        if (o->ry) {
                            func_02011688(tmp.m, o->ry);
                            func_020111e4(&a, &tmp, &a);
                            func_020111e4(&b, &tmp, &b);
                        }
                        if (o->rz) {
                            func_020116ec(tmp.m, o->rz);
                            func_020111e4(&a, &tmp, &a);
                            func_020111e4(&b, &tmp, &b);
                        }
                    } else {
                        if (o->rz) {
                            func_020116ec(tmp.m, o->rz);
                            func_020111e4(&a, &tmp, &a);
                            func_020111e4(&b, &tmp, &b);
                        }
                        if (o->ry) {
                            func_02011688(tmp.m, o->ry);
                            func_020111e4(&a, &tmp, &a);
                            func_020111e4(&b, &tmp, &b);
                        }
                        if (o->rx) {
                            func_02011620(tmp.m, o->rx);
                            func_020111e4(&a, &tmp, &a);
                            func_020111e4(&b, &tmp, &b);
                        }
                    }
                    if (o->sx != 0x1000 || o->sy != 0x1000 || o->sz != 0x1000) {
                        func_020115a8((struct s_020115a8 *)&tmp, o->sx, o->sy, o->sz);
                        func_020111e4(&a, &tmp, &a);
                    }
                    if (o->f80) {
                        if (o->simpleflags.on)
                            func_0200cb50(o, 0, &a, &b);
                    } else
                        func_0200c874(o, 0, &a, &b);
                    o->draw(o, 0);
                }
            }
        }
    }
}
