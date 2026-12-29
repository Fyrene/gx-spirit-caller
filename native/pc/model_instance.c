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

int Object3d_FreeResources(Context *p) {
    if (!p)
        return 0;
    if (p->f274)
        Memory_FreeBlock(p->f274);
    if (p->f280)
        Memory_FreeBlock(p->f280);
    Object3d_FreeModelArrays(&p->model);
    Object3d_FreeNodeAnimation(p->f80);
    Object3d_FreeColourTracks(p->tiledata);
    Object3d_FreeMatrixTracks(p->animdata);
    Object3d_FreeTextureTracks(p->trackdataA);
    Object3d_FreeVisibilityTracks(p->trackdataB);
    Object3d_FreeColourStates(p->f94);
    Object3d_FreeMatrixStates(p->f8c);
    Object3d_FreeTextureStates(p->fa0);
    Object3d_FreeVisibilityStates(p->fa8);
    if (p->pose_archive)
        Memory_FreeBlock(p->pose_archive);
    if (p->texture_archive)
        Memory_FreeBlock(p->texture_archive);
    if (p->archive)
        Memory_FreeBlock(p->archive);
    return 1;
}
Context *Object3d_Activate(Context *o) {
    int i;
    o->global8 = gObject3dState.flags;
    o->global10 = gObject3dState.reserved;
    if (o->model.f18 != 0 && Object3d_PrepareTextures(o) == 0) {
        Fill32(0, o, sizeof *o);
        return 0;
    }
    o->flags = (o->flags & ~1) | 5;
    o->sx = 0x1000;
    o->sy = 0x1000;
    o->sz = 0x1000;
    o->draw = Object3d_DrawNode;
    o->release = Object3d_FreeResources;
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

Context *Object3d_Create(Result *o) {
    Context *p = Object3d_FindFree();
    if (p == 0)
        return 0;
    if (o == 0)
        return 0;
    Fill32(0, p, sizeof(Context));
    p->model = *o;
    return Object3d_Activate(p);
}
Context *Object3d_CreateWithAnimation(Result *o, TrackDataA *src, int flag) {
    Context *p = Object3d_FindFree();
    if (p == 0)
        return 0;
    if (o == 0)
        return 0;
    Fill32(0, p, sizeof(Context));
    p->model = *o;
    if (flag == 1) {
        Context *r = Object3d_Activate(p);
        if (r != 0 && src != 0) {
            r->f98 = src;
            r->textureMode = flag;
        }
        return r;
    }
    return 0;
}
Context *Object3d_CreateChild(Result *o, Context *a2) {
    Context *p = Object3d_FindFree();
    if (p == 0)
        return 0;
    if (o == 0)
        return 0;
    Fill32(0, p, sizeof *p);
    p->model = *o;
    if (p->model.f18 != 0) {
        Memory_FreeBlock((void *)p->model.f18);
        p->model.f18 = 0;
    }
    if (p->model.f1c != 0) {
        Memory_FreeBlock((void *)p->model.f1c);
        p->model.f1c = 0;
    }
    p->f27c = a2;
    return Object3d_Activate(p);
}
Context *Object3d_CreateAnimatedChild(Result *arg0, Context *arg1, TrackDataA *arg2, int arg3) {
    Context *r = Object3d_CreateChild(arg0, arg1);
    Context *p;
    if (r == 0) {
        return 0;
    }
    if (arg3 != 1) {
        return r;
    }
    p = Object3d_Activate(r);
    if (p != 0 && arg2 != 0) {
        p->f98 = arg2;
        p->textureMode = arg3;
    }
    return p;
}
