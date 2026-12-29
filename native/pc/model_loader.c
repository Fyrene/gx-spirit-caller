#include "model_loader.h"
#include "resources.h"
#include <stdint.h>
#include <string.h>
_Static_assert(sizeof(Source) == 96 && sizeof(Src_0200b250) == 32 && sizeof(SrcEntry_0200b2f4) == 8 &&
                   sizeof(Obj2) == 64,
               "native YIMD layout");
int Object3d_FreeModelArrays(Result *p) {
    if (!p)
        return 0;
    if (p->f00)
        Memory_FreeBlock(p->f00);
    if (p->f04)
        Memory_FreeBlock(p->f04);
    if (p->f08)
        Memory_FreeBlock(p->f08);
    if (p->f0c)
        Memory_FreeBlock(p->f0c);
    if (p->f10)
        Memory_FreeBlock(p->f10);
    if (p->f14)
        Memory_FreeBlock(p->f14);
    if (p->f18)
        Memory_FreeBlock(p->f18);
    if (p->f1c)
        Memory_FreeBlock(p->f1c);
    return 1;
}

static int Object3d_CopyMaterials(void *a, const void *b, int c) {
    MIi_CpuCopyFast(b, a, c * 0x58);
    return 1;
}

static int Object3d_CopyNodeIndices(void *a, const void *b, int c) {
    MIi_CpuCopyFast(b, a, c << 2);
    return 1;
}

static int Object3d_CopyNodes(void *a, const void *b, int c) {
    MIi_CpuCopyFast(b, a, c * 0x68);
    return 1;
}

static int Object3d_InitTextureEntries(Dst_0200b250 *dst, const Src_0200b250 *src, const char *base, unsigned int n) {
    unsigned int i;

    for (i = 0; i < n; i++) {
        Fill32(0, &dst[i], sizeof *dst);
        dst[i].a = src[i].a;
        dst[i].h4 = src[i].h4;
        dst[i].h6 = src[i].h6;
        dst[i].w8 = base + src[i].w8;
        dst[i].wc = src[i].wc;
        dst[i].w10 = base + src[i].w10;
        dst[i].w14 = src[i].w14;
        dst[i].w18 = -1;
        dst[i].w1c = src[i].w18;
    }
    return 1;
}

static int Object3d_InitPaletteEntries(DestEntry_0200b2f4 *dest, const SrcEntry_0200b2f4 *src, char *base,
                         unsigned int count) {
    unsigned int i;
    for (i = 0; i < count; i++) {
        Fill32(0, dest, sizeof *dest);
        dest->f0 = base + src[i].field0;
        dest->f4 = src[i].field4;
        dest->f8 = -1;
        dest++;
    }
    return 1;
}

extern int Object3d_CopyDrawIndices(unsigned char *, const unsigned int *, unsigned);
static int Object3d_CopyDisplayLists(E8 *base, const int *a1, char *addend, unsigned count) {
    unsigned i;

    for (i = 0; i < count; i++) {
        char *v = addend;
        v += a1[i * 2];
        base[i].hi = a1[i * 2 + 1];
        base[i].v = v;
    }
    return 1;
}
static Result *Object3d_CreateModel(Source *s) {
    Result *d = Memory_AllocForGroup(sizeof *d, _Alignof(Result), 0);
    if (d) {

        Fill32(0, d, sizeof *d);
        d->f20 = s->f38;
        d->f24 = s->f48;
        d->f28 = s->f50;
        d->f2c = s->f58;
        d->f30 = s->f5c;
        d->f0c = Memory_AllocForGroup((s->f38 * 4), 4, 0);
        if (!d->f0c)
            goto allocation_failed;
        Object3d_CopyNodeIndices(d->f0c, (const char *)s + s->f3c, s->f38);
        if (d->f20 > 31) {
            d->f10 = Memory_AllocForGroup((d->f20 * 0x60), 4, 0);
            if (!d->f10)
                goto allocation_failed;
        }
        d->f00 = Memory_AllocForGroup((s->f20 * 0x58), 4, 0);
        if (!d->f00)
            goto allocation_failed;
        Object3d_CopyMaterials(d->f00, (const char *)s + s->f24, s->f20);
        d->f08 = Memory_AllocForGroup((s->f30 * 0x68), 4, 0);
        if (!d->f08)
            goto allocation_failed;
        Object3d_CopyNodes(d->f08, (const char *)s + s->f34, s->f30);
        if (s->f48 > 0) {
            d->f18 = Memory_AllocForGroup(s->f48 * sizeof(Dst_0200b250), 8, 0);
            if (!d->f18)
                goto allocation_failed;
            Object3d_InitTextureEntries(d->f18, (const Src_0200b250 *)((const char *)s + s->f4c), (const char *)s,
                          s->f48);
        }
        if (s->f50 > 0) {
            d->f1c = Memory_AllocForGroup(s->f50 * sizeof(DestEntry_0200b2f4), 8, 0);
            if (!d->f1c)
                goto allocation_failed;
            Object3d_InitPaletteEntries(d->f1c, (const SrcEntry_0200b2f4 *)((const char *)s + s->f54),
                          (char *)s, s->f50);
        }
        d->f04 = Memory_AllocForGroup(s->f28 * sizeof(E8), 8, 0);
        if (!d->f04)
            goto allocation_failed;
        Object3d_CopyDisplayLists(d->f04, (const int *)((const char *)s + s->f2c), (char *)s, s->f28);
        d->f14 = Memory_AllocForGroup(s->f40, 4, 0);
        if (!d->f14)
            goto allocation_failed;
        Object3d_CopyDrawIndices(d->f14, (const unsigned int *)((const char *)s + s->f44), s->f40);
    }
    return d;

allocation_failed:
    if (d) {
        Object3d_FreeModelArrays(d);
        Memory_FreeBlock(d);
    }
    return 0;
}

/* The writable archive must outlive the model. Check all seven source
 * spans and all nested pointers before the original loader allocates. */
static int span(size_t bytes, int offset, int count, unsigned stride) {
    return offset >= 0 && !(offset & 3) && (size_t)offset <= bytes && count >= 0 &&
           (size_t)count <= (bytes - offset) / stride;
}
Result *duel_model_open(void *data, size_t bytes) {
    if (!data || ((uintptr_t)data & 3) || bytes < sizeof(Source) || bytes > 0x100000 ||
        memcmp(data, "YIMD", 4))
        return NULL;
    const char *p = data;
    Source *s = data;
    if (!span(bytes, s->f24, s->f20, 88) || !span(bytes, s->f2c, s->f28, 8) ||
        !span(bytes, s->f34, s->f30, 104) || !span(bytes, s->f3c, s->f38, 4) ||
        !span(bytes, s->f44, s->f40, 4) || !span(bytes, s->f4c, s->f48, 32) ||
        !span(bytes, s->f54, s->f50, 8))
        return NULL;
    for (int i = 0; i < s->f28; i++) {
        const int *list = (const int *)(p + s->f2c) + 2 * i;
        if (!span(bytes, list[0], list[1], 1) || (list[1] & 3))
            return NULL;
    }
    for (int i = 0; i < s->f30; i++) {
        const char *node = p + s->f34 + 104 * i;
        short count, start;
        memcpy(&count, node + 68, 2);
        memcpy(&start, node + 70, 2);
        if (start < 0 || count < 0 || start + 2 * count > s->f40)
            return NULL;
        const unsigned *sequence = (const unsigned *)(p + s->f44) + start;
        for (int j = 0; j < count; j++) {
            unsigned material = sequence[2 * j], list = sequence[2 * j + 1];
            if (material >= 32 || material >= (unsigned)s->f20 || list >= 128 ||
                list >= (unsigned)s->f28)
                return NULL;
        }
    }
    for (int i = 0; i < s->f48; i++) {
        const Src_0200b250 *r = (const Src_0200b250 *)(p + s->f4c) + i;
        if ((unsigned)r->w8 >= bytes || (unsigned)r->w10 >= bytes || (unsigned)r->wc > bytes - r->w8 ||
            ((signed char)r->a == 5 && (unsigned)r->w14 > bytes - r->w10))
            return NULL;
    }
    for (int i = 0; i < s->f50; i++) {
        const int *entry = (const int *)(p + s->f54) + 2 * i;
        if ((unsigned)entry[0] >= bytes || (unsigned)entry[1] > bytes - entry[0])
            return NULL;
    }
    return Object3d_CreateModel(s);
}
void duel_model_close(Result *model) {
    if (model) {
        Object3d_FreeModelArrays(model);
        Memory_FreeBlock(model);
    }
}
