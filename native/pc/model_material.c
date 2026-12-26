#include <nitro/g3.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef long long s64;

#include "object_draw.h"
#include "rotation.h"
#include "camera_ports.h"
#include <stdlib.h>
#include <string.h>
enum { FractionBits = 12 };
typedef Dst_0200b250 Texture;
typedef DestEntry_0200b2f4 Palette;
extern unsigned char host_io[8192];
_Static_assert(sizeof(ModelMaterial) == 88, "YIMD material");
typedef enum { OPAQUE, TRANSPARENT } ColourZero;
extern int func_0200bef4(int x);
extern int func_0200bf4c(int x);
extern int func_0200bfa4(int a, int b);
extern int func_0200bfcc(int a, int b);
static inline ColourZero colourZero(Texture *s) {
    if (s->w1c)
        return OPAQUE;
    return TRANSPARENT;
}

void func_0200ce5c(Context *obj, Texture *s, ModelMaterial *t, int mode, unsigned int addr) {
    int sizeS, sizeT, repeat, flip;
    ColourZero transparent;
    if (obj == 0)
        return;
    if (s == 0) {
        *(volatile u32 *)(host_io + 0x4a8) = 0;
        return;
    }
    transparent = colourZero(s);
    if (obj->material.b10)
        transparent = TRANSPARENT;
    flip = func_0200bfcc(t->b49, t->b4a);
    repeat = func_0200bfa4(t->b49, t->b4a);
    sizeT = func_0200bf4c(s->h6);
    sizeS = func_0200bef4(s->h4);
    *(volatile u32 *)(host_io + 0x4a8) = (addr >> 3) | (s->a << 26) | ((u32)mode << 30) |
                                         (sizeS << 20) | (sizeT << 23) | (repeat << 16) | (flip << 18) |
                                         (transparent << 29);
    if (mode != 2 && mode != 3)
        return;
    {
        int y = (s->h6 >> 1) << 4;
        int x = (s->h4 >> 1) << 4;
        *(volatile u32 *)(host_io + 0x488) =
            (unsigned short)(short)x | ((u32)(unsigned short)(short)y << 16);
    }
}
void func_0200cf64(unsigned int x, int mode) {
    int shift = 4 - (mode == 2 ? 1 : 0);
    *(volatile u32 *)(host_io + 0x4ac) = x >> shift;
}

#define REG_MTX_MODE (*(volatile u32 *)(host_io + 0x440))
#define REG_MTX_IDENTITY (*(volatile u32 *)(host_io + 0x454))
#define REG_POLYGON_ATTR (*(volatile u32 *)(host_io + 0x4a4))
#define REG_DIF_AMB (*(volatile u32 *)(host_io + 0x4c0))
#define REG_SPE_EMI (*(volatile u32 *)(host_io + 0x4c4))

static inline u16 rgb5(int r, int g, int b) { return r | (g << 5) | (b << 10); }

static inline int fxMul(int a, int b, int shift) { return ((s64)a * b) >> shift; }

/* Sends material `idx` of a model to the 3D hardware: colours, polygon attributes,
 * texture matrix, texture and palette, each with its running animation. Returns 0
 * if there is nothing to draw. */
int func_0200cf88(Context *o, int idx) {
    if (!o || !o->model.f00)
        return 0;
    if ((unsigned)idx >= 32)
        abort();
    Context *resource = o->parent;
    int lights, alpha, cull, i;
    ModelMaterial *e;
    u16 c0, c1, c2, c3; /* diffuse, ambient, specular, emission */
    u32 attr = 0;

    e = &((ModelMaterial *)o->model.f00)[idx];

    if (!(o->enabled & (1u << idx)))
        return 0;
    alpha = e->alpha;
    if (o->material.noalpha)
        alpha = 0;
    else if (((ModelMaterial *)o->model.f00)->b46 == 1)
        alpha = 0;
    else if (o->hidden & (1u << idx))
        alpha = 0;
    if (o->poly.ownlights || !o->material.lights) {
        lights = (e->light0 ? 1 : 0) | (e->light1 ? 2 : 0) | (e->light2 ? 4 : 0) | (e->light3 ? 8 : 0);
    } else {
        lights = o->material.lightmask;
    }
    c0 = rgb5(e->rgb[0], e->rgb[1], e->rgb[2]);
    c1 = rgb5(e->rgb[3], e->rgb[4], e->rgb[5]);
    c2 = rgb5(e->rgb[6], e->rgb[7], e->rgb[8]);
    c3 = rgb5(e->rgb[9], e->rgb[10], e->rgb[11]);
    if (e->texture >= 0 && lights == 0)
        c3 = 0x7fff;
    if (e->texture >= 0) {
        if (o->material.c0)
            c0 = o->colors[0];
        if (o->material.c1)
            c1 = o->colors[1];
        if (o->material.c2)
            c2 = o->colors[2];
        if (o->material.c3)
            c3 = o->colors[3];
    }
    if (o->tiledata && (unsigned)idx < o->tiledata->count) {
        TileEntry *time = o->tileentries + idx;
        TileGroup *track = o->tiledata->groups[idx];
        if (track && track->count) {
            u8 rgb[13];
            for (i = 0; i < 13; i++) {
                Cell *curve = track->cells[i];
                TileValue *step = &time->values[i];
                rgb[i] = 0;
                if (!curve->height)
                    abort();
                step->q = step->value / curve->height;
                if ((unsigned)step->q < curve->width)
                    rgb[i] = ((u8 *)curve->data)[step->q];
            }
            c0 = rgb5(rgb[0], rgb[1], rgb[2]);
            c1 = rgb5(rgb[3], rgb[4], rgb[5]);
            c2 = rgb5(rgb[6], rgb[7], rgb[8]);
            c3 = rgb5(rgb[9], rgb[10], rgb[11]);
            alpha = rgb[12];
        }
    }
    if (o->material.scalealpha && (o->scale & (1u << idx)))
        alpha = alpha * o->poly.alpha / 31;
    if (!o->material.noalpha && ((ModelMaterial *)o->model.f00)->b46 == 0 &&
        !(o->hidden & (1u << idx)) && alpha == 0)
        return 0;
    REG_DIF_AMB = c0 | (c1 << 16) | 0x8000;
    if (o->material.c2 || o->material.c3)
        REG_SPE_EMI = c2 | (c3 << 16) | 0x8000;
    else
        REG_SPE_EMI = c2 | (c3 << 16);
    gObject3dState.ambient = c1;
    cull = o->material.owncull ? o->material.cull : e->cull;
    if (o->material.depth)
        attr |= 0x800;
    if (o->material.fog)
        attr |= 0x8000;
    if (o->poly.mode == 1)
        attr |= 0x4000;
    if (o->poly.animate) {
        o->poly.id = gObject3dState.first + gObject3dState.field;
        gObject3dState.field++;
        if (gObject3dState.field >= gObject3dState.limit)
            gObject3dState.field = 0;
    }
    lights |= o->poly.mode << 4;
    REG_POLYGON_ATTR = attr | (lights | (cull << 6)) | (o->poly.id << 24) | (alpha << 16);
    REG_MTX_MODE = 3;
    REG_MTX_IDENTITY = 0;
    camera_identity(3);
    if (o->animdata && (unsigned)idx < o->animdata->count && o->animdata->groups &&
        o->animdata->groups[idx] && o->animdata->groups[idx]->count) {
        float values[5];
        int v[5], matrix[12];
        int a, b, c, d;
        AnimEntry *time = o->animentries + idx;
        Anim **curves = o->animdata->groups[idx]->anims;
        Texture *tex;
        u16 angle;
        int w, h, sinv, cosv;

        for (i = 0; i < 5; i++) {
            unsigned frame = time->values[i].index;
            if (frame >= curves[i]->count)
                abort();
            memcpy(&values[i], (const char *)curves[i]->values + frame * sizeof(float), sizeof(float));
            v[i] = (int)(values[i] > 0.0f ? 0.5f + 4096.0f * values[i] : 4096.0f * values[i] - 0.5f);
        }
        if (!resource)
            tex = &((Texture *)o->model.f18)[e->texture];
        else
            tex = &((Texture *)resource->model.f18)[e->texture];
        angle = (u16)(int)(8.0f * ((float)v[4] / 180.0f));
        w = tex->h4;
        h = tex->h6;
        sinv = pc_sine(angle >> 4);
        cosv = pc_cosine(angle >> 4);
        a = fxMul(v[2], sinv, FractionBits);
        b = fxMul(v[2], cosv, FractionBits);
        c = fxMul(v[3], sinv, FractionBits);
        d = fxMul(v[3], cosv, FractionBits);
        matrix[0] = b;
        matrix[1] = c * -h / w;
        matrix[2] = 0;
        matrix[3] = a * w / h;
        matrix[4] = d;
        matrix[5] = 0;
        matrix[6] = 0;
        matrix[7] = 0;
        matrix[8] = 0;
        matrix[9] = (-a - b + v[2]) * w * 8 - fxMul(v[2], v[0], FractionBits - 4) * w;
        matrix[10] =
            (c - d + v[3] + (2 << FractionBits)) * h * 8 + fxMul(v[3], v[1], FractionBits - 4) * h;
        matrix[11] = 0;
        G3_LoadMtx43(matrix);
    }
    REG_MTX_MODE = 2;
    {
        Texture *texture = 0;
        u32 texaddr = 0;
        u32 paladdr = 0;
        int format = 0;
        int texgen;

        if (resource && e->texture >= 0) {
            texture = &((Texture *)resource->model.f18)[e->texture];
            if (texture) {
                format = texture->a;
                texaddr = texture->w18;
            }
        } else if (e->texture >= 0) {
            texture = &((Texture *)o->model.f18)[e->texture];
            if (texture) {
                int i;
                for (i = 0; i < 8; i++) {
                    if (e->texture == o->entries[i].index) {
                        texture = &o->entries[i].texture;
                        break;
                    }
                }
                format = texture->a;
                texaddr = texture->w18;
            }
        }
        if (resource && e->palette >= 0) {
            Palette *pal = &((Palette *)resource->model.f1c)[e->palette];
            if (pal)
                paladdr = pal->f8;
        } else if (e->palette >= 0) {
            int index = e->palette;
            Palette *pal = &((Palette *)o->model.f1c)[index];
            if (pal) {
                for (i = 0; i < 8; i++) {
                    if (index == o->entries2[i].index) {
                        pal = &o->entries2[i].palette;
                        break;
                    }
                }
                paladdr = pal->f8;
            }
        }
        if (o->textureMode && o->trackdataA && (unsigned)idx < o->trackdataA->count) {
            TrackEntry *time = o->trackentriesA + idx;
            if (time->on && o->textureMode == 1) {
                TrackA *track = o->trackdataA->tracks[idx];
                if (track && track->pad) {
                    if ((unsigned)time->pos.index >= track->count)
                        abort();
                    int ti = ((u8 *)track->pad8)[time->pos.index];
                    int pi;
                    if (resource && ti >= 0) {
                        texture = &((Texture *)resource->model.f18)[ti];
                        texaddr = texture->w18;
                    } else {
                        texaddr = ((Texture *)o->model.f18)[ti].w18;
                    }
                    pi = ((u8 *)track->padc)[time->pos.index];
                    if (resource && pi >= 0)
                        paladdr = ((Palette *)resource->model.f1c)[pi].f8;
                    else
                        paladdr = ((Palette *)o->model.f1c)[pi].f8;
                }
            }
        }
        if (((void **)o->f280) && ((void **)o->f280)[idx])
            texgen = 3;
        else
            texgen = 1;
        func_0200ce5c(o, texture, e, texgen, texaddr);
        func_0200cf64(paladdr, format);
    }
    return 1;
}
