#include "object_draw.h"
#include "camera_ports.h"
struct M43 gScriptCameraMatrix;
void Object3d_Draw(void) {
    unsigned group;
    int i;
    Camera *cam;
    Context *o;
    Mtx a, b, tmp, baseA, baseB;
    Object3d_GetView(0);
    Object3d_UpdateFade();
    gObject3dState.field = 0;
    for (group = 0; group < 2; group++) {
        cam = Object3d_GetView(group);
        if (cam->fa8) {
            if (cam->fb0)
                cam->fb0(cam);
            camera_identity(3);
            camera_select(2);
            Object3d_CopyMatrix(&cam->view, &baseA);
            Object3d_CopyMatrix(&cam->normal, &baseB);
            for (i = 0; i < gObject3dState.count; i++) {
                o = &gObject3dState.objects[i];
                if (o->f7c.mode == group && (!o->parent || !o->parent->active) && !o->active && o->on &&
                    o->live) {
                    Object3d_CopyMatrix(&baseA, &a);
                    Object3d_CopyMatrix(&baseB, &b);
                    if (o->x || o->y || o->z) {
                        Object3d_MakeTranslationMatrix((mtx33_t *)&tmp, o->x, o->y, o->z);
                        Object3d_MultiplyMatrices(&a, &tmp, &a);
                    }
                    if (o->f7c.b25)
                        MTX_Concat43(&gScriptCameraMatrix, (struct M43 *)&a, (struct M43 *)&a);
                    if (o->material.b12) {
                        if (o->rx) {
                            Object3d_MakeRotationX(tmp.m, o->rx);
                            Object3d_MultiplyMatrices(&a, &tmp, &a);
                            Object3d_MultiplyMatrices(&b, &tmp, &b);
                        }
                        if (o->ry) {
                            Object3d_MakeRotationY(tmp.m, o->ry);
                            Object3d_MultiplyMatrices(&a, &tmp, &a);
                            Object3d_MultiplyMatrices(&b, &tmp, &b);
                        }
                        if (o->rz) {
                            Object3d_MakeRotationZ(tmp.m, o->rz);
                            Object3d_MultiplyMatrices(&a, &tmp, &a);
                            Object3d_MultiplyMatrices(&b, &tmp, &b);
                        }
                    } else {
                        if (o->rz) {
                            Object3d_MakeRotationZ(tmp.m, o->rz);
                            Object3d_MultiplyMatrices(&a, &tmp, &a);
                            Object3d_MultiplyMatrices(&b, &tmp, &b);
                        }
                        if (o->ry) {
                            Object3d_MakeRotationY(tmp.m, o->ry);
                            Object3d_MultiplyMatrices(&a, &tmp, &a);
                            Object3d_MultiplyMatrices(&b, &tmp, &b);
                        }
                        if (o->rx) {
                            Object3d_MakeRotationX(tmp.m, o->rx);
                            Object3d_MultiplyMatrices(&a, &tmp, &a);
                            Object3d_MultiplyMatrices(&b, &tmp, &b);
                        }
                    }
                    if (o->sx != 0x1000 || o->sy != 0x1000 || o->sz != 0x1000) {
                        Object3d_MakeScaleMatrix((struct s_020115a8 *)&tmp, o->sx, o->sy, o->sz);
                        Object3d_MultiplyMatrices(&a, &tmp, &a);
                    }
                    if (o->f80) {
                        if (o->simpleflags.on)
                            Object3d_TransformAnimatedNodes(o, 0, &a, &b);
                    } else
                        Object3d_TransformNodes(o, 0, &a, &b);
                    o->draw(o, 0);
                }
            }
        }
    }
}
