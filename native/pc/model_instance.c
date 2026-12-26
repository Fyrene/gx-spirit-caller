#include "model_instance.h"
#include "resources.h"
#include "texture_queue.h"
Context *Object3d_FindFree(void) {
    int i = 0;
    Context *o;
    int n = gObject3dState.count;
    Context *objs;

    if (n > 0) {
        objs = gObject3dState.objects;
        o = objs;
        do {
            if (o->on == 0) {
                Fill32(0, &objs[i], sizeof(Context));
                return &gObject3dState.objects[i];
            }
            i++;
            o++;
        } while (i < n);
    }
    return 0;
}

int func_0200ade8(Context *p) {
    if (!p)
        return 0;
    if (p->f274)
        Task_InvokeLocked(p->f274);
    if (p->f280)
        Task_InvokeLocked(p->f280);
    func_0200ae70(&p->model);
    func_0200af08(p->f80);
    func_0200af24(p->tiledata);
    func_0200afc8(p->animdata);
    func_0200b06c(p->trackdataA);
    func_0200b0c8(p->trackdataB);
    func_0200b124(p->f94);
    func_0200b140(p->f8c);
    func_0200b15c(p->fa0);
    func_0200b178(p->fa8);
    if (p->pose_archive)
        Task_InvokeLocked(p->pose_archive);
    if (p->texture_archive)
        Task_InvokeLocked(p->texture_archive);
    if (p->archive)
        Task_InvokeLocked(p->archive);
    return 1;
}
Context *func_0200edb8(Context *o) {
    int i;
    o->global8 = gObject3dState.flags;
    o->global10 = gObject3dState.reserved;
    if (o->model.f18 != 0 && func_0201083c(o) == 0) {
        Fill32(0, o, sizeof *o);
        return 0;
    }
    o->flags = (o->flags & ~1) | 5;
    o->sx = 0x1000;
    o->sy = 0x1000;
    o->sz = 0x1000;
    o->draw = func_0200da18;
    o->release = func_0200ade8;
    o->self = o;
    for (i = 0; i < 8; i++)
        o->entries[i].value = -1;
    for (i = 0; i < 8; i++)
        o->entries2[i].value = -1;
    o->a = -1;
    o->b = -1;
    o->c = -1;
    o->d = 0;
    o->flags2 |= 0x20000000;
    return o;
}

Context *func_0200eea8(Result *o) {
    Context *p = Object3d_FindFree();
    if (p == 0)
        return 0;
    if (o == 0)
        return 0;
    Fill32(0, p, sizeof(Context));
    p->model = *o;
    return func_0200edb8(p);
}
Context *func_0200eef0(Result *o, TrackDataA *src, int flag) {
    Context *p = Object3d_FindFree();
    if (p == 0)
        return 0;
    if (o == 0)
        return 0;
    Fill32(0, p, sizeof(Context));
    p->model = *o;
    if (flag == 1) {
        Context *r = func_0200edb8(p);
        if (r != 0 && src != 0) {
            r->f98 = src;
            r->textureMode = flag;
        }
        return r;
    }
    return 0;
}
Context *func_0200ef60(Result *o, Context *a2) {
    Context *p = Object3d_FindFree();
    if (p == 0)
        return 0;
    if (o == 0)
        return 0;
    Fill32(0, p, sizeof *p);
    p->model = *o;
    if (p->model.f18 != 0) {
        Task_InvokeLocked((void *)p->model.f18);
        p->model.f18 = 0;
    }
    if (p->model.f1c != 0) {
        Task_InvokeLocked((void *)p->model.f1c);
        p->model.f1c = 0;
    }
    p->f27c = a2;
    return func_0200edb8(p);
}
Context *func_0200efe0(Result *arg0, Context *arg1, TrackDataA *arg2, int arg3) {
    Context *r = func_0200ef60(arg0, arg1);
    Context *p;
    if (r == 0) {
        return 0;
    }
    if (arg3 != 1) {
        return r;
    }
    p = func_0200edb8(r);
    if (p != 0 && arg2 != 0) {
        p->f98 = arg2;
        p->textureMode = arg3;
    }
    return p;
}
