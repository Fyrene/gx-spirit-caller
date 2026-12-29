/* 0200b59c..0200ba00. Disk records refer to the archive member, which
 * stays alive until the owner has released its playback tables. */
#include "animation_loader.h"
#include "resources.h"
#include <limits.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char prefix[24];
    unsigned frames, pad1, scale, pad2, rotation, pad3, translation, count, tracks;
} PoseHeader;
typedef struct {
    char prefix[24];
    unsigned count, offset;
} Header;
typedef struct {
    unsigned value;
    unsigned short a, b;
    unsigned offset;
} Texture;
typedef struct {
    unsigned count, unused, values, lengths;
} TextureItem;
typedef struct {
    unsigned kind;
    int value;
    unsigned short a, b;
    unsigned offset;
} Material;
typedef struct {
    unsigned short width, height;
    unsigned data;
} MaterialItem;
typedef struct {
    int kind;
    unsigned short count, length;
    unsigned x, y, z, pad;
} Color;
_Static_assert(sizeof(PoseHeader) == 60 && sizeof(Header) == 32 && sizeof(Texture) == 12 &&
                   sizeof(TextureItem) == 16 && sizeof(Material) == 16 && sizeof(MaterialItem) == 8 &&
                   sizeof(Color) == 24,
               "animation records");
_Static_assert(sizeof(TileEntry) == 56 && sizeof(AnimEntry) == 24 && sizeof(TrackEntry) == 8,
               "playback cursors");
static void *allocate(unsigned count, size_t stride) {
    if (count > INT_MAX / stride)
        abort();
    size_t size = count * stride;
    void *p = Memory_AllocForGroup((int)size, 8, 0);
    memset(p, 0, size);
    return p;
}
static int span(size_t bytes, unsigned off, unsigned count, size_t stride, unsigned align) {
    return off <= bytes && off % align == 0 && count <= (bytes - off) / stride;
}
static int header(const void *p, size_t bytes, size_t stride, const char *tag) {
    if (!p || ((uintptr_t)p & 3) || bytes < sizeof(Header) || bytes > 0x100000 || memcmp(p, tag, 4))
        return 0;
    const Header *h = p;
    return span(bytes, h->offset, h->count, stride, 4);
}
PoseData *open_pose(void *data, size_t n) {
    char *p = data;
    if (!p || ((uintptr_t)p & 3) || n < sizeof(PoseHeader) || n > 0x100000 || memcmp(p, "YICA", 4))
        return NULL;
    const PoseHeader *h = data;
    if (!span(n, h->scale, 1, 4, 4) || !span(n, h->rotation, 1, 4, 4) ||
        !span(n, h->translation, 1, 4, 4) || !span(n, h->tracks, h->count, sizeof(PoseTrack), 2))
        return NULL;
    PoseData *d = allocate(1, sizeof *d);
    *d = (PoseData){
        h->frames, (int *)(p + h->scale),       (int *)(p + h->rotation), (int *)(p + h->translation),
        h->count,  (PoseTrack *)(p + h->tracks)};
    return d;
}
AnimData *open_texture(void *data, size_t n) {
    char *p = data;
    if (!header(p, n, sizeof(Texture), "YITA"))
        return NULL;
    const Header *h = data;
    const Texture *r = (const Texture *)(p + h->offset);
    for (unsigned i = 0; i < h->count; i++) {
        if (!span(n, r[i].offset, 5, sizeof(TextureItem), 4))
            return NULL;
        const TextureItem *items = (const TextureItem *)(p + r[i].offset);
        for (int j = 0; j < 5; j++) {
            const TextureItem *a = items + j;
            if (a->values >= n || a->lengths >= n || !span(n, a->lengths, a->count, 2, 2) ||
                (r[i].value && !a->count))
                return NULL;
        }
    }
    AnimData *out = allocate(1, sizeof *out);
    out->count = h->count;
    out->groups = allocate(out->count, sizeof *out->groups);
    for (unsigned i = 0; i < out->count; i++) {
        AnimGroup *g = out->groups[i] = allocate(1, sizeof *g);
        g->count = r[i].value;
        g->a = r[i].a;
        g->b = r[i].b;
        g->anims = allocate(5, sizeof *g->anims);
        const TextureItem *items = (const TextureItem *)(p + r[i].offset);
        for (int j = 0; j < 5; j++) {
            Anim *a = g->anims[j] = allocate(1, sizeof *a);
            a->count = items[j].count;
            a->values = p + items[j].values;
            a->lengths = (unsigned short *)(p + items[j].lengths);
        }
    }
    return out;
}
TileData *open_material(void *data, size_t n) {
    char *p = data;
    if (!header(p, n, sizeof(Material), "YIMA") || (unsigned char)p[6] != 0x67 ||
        (unsigned char)p[7] != 0x9f)
        return NULL;
    const Header *h = data;
    const Material *r = (const Material *)(p + h->offset);
    for (unsigned i = 0; i < h->count; i++) {
        if (!r[i].kind)
            continue;
        if (!span(n, r[i].offset, 13, sizeof(MaterialItem), 4))
            return NULL;
        const MaterialItem *items = (const MaterialItem *)(p + r[i].offset);
        for (int j = 0; j < 13; j++)
            if (items[j].data >= n ||
                !span(n, items[j].data, items[j].width, items[j].height ? items[j].height : 1, 1))
                return NULL;
    }
    TileData *out = allocate(1, sizeof *out);
    out->count = h->count;
    out->groups = allocate(out->count, sizeof *out->groups);
    for (unsigned i = 0; i < h->count; i++) {
        TileGroup *g = out->groups[i] = allocate(1, sizeof *g);
        g->count = r[i].kind;
        g->cells = allocate(13, sizeof *g->cells);
        for (int j = 0; j < 13; j++)
            g->cells[j] = allocate(1, sizeof(Cell));
        if (!g->count)
            continue;
        g->value = r[i].value;
        g->a = r[i].a;
        g->b = r[i].b;
        const MaterialItem *items = (const MaterialItem *)(p + r[i].offset);
        for (int j = 0; j < 13; j++)
            *g->cells[j] = (Cell){items[j].width, items[j].height, p + items[j].data};
    }
    return out;
}
TrackDataA *open_color(void *data, size_t n) {
    char *p = data;
    if (!header(p, n, sizeof(Color), "YIMA") || (unsigned char)p[6] != 0x68 ||
        (unsigned char)p[7] != 0x9f)
        return NULL;
    const Header *h = data;
    const Color *r = (const Color *)(p + h->offset);
    for (unsigned i = 0; i < h->count; i++)
        if (r[i].kind &&
            (r[i].x >= n || r[i].y >= n || r[i].z >= n || !span(n, r[i].z, r[i].count, 2, 2)))
            return NULL;
    TrackDataA *out = allocate(1, sizeof *out);
    out->count = h->count;
    out->tracks = allocate(out->count, sizeof *out->tracks);
    for (unsigned i = 0; i < h->count; i++) {
        TrackA *t = out->tracks[i] = allocate(1, sizeof *t);
        t->pad = r[i].kind;
        if (t->pad)
            *t = (TrackA){r[i].kind,  r[i].count, r[i].length,
                          p + r[i].x, p + r[i].y, (unsigned short *)(p + r[i].z)};
    }
    return out;
}
TileEntry *Object3d_AllocColourStates(unsigned n) { return allocate(n, sizeof(TileEntry)); }
AnimEntry *Object3d_AllocMatrixStates(unsigned n) { return allocate(n, sizeof(AnimEntry)); }
TrackEntry *Object3d_AllocTextureStates(unsigned n) { return allocate(n, sizeof(TrackEntry)); }
TrackEntry *Object3d_AllocVisibilityStates(unsigned n) { return allocate(n, sizeof(TrackEntry)); }
int Object3d_FreeColourTracks(TileData *c) {
    if (!c)
        return 0;
    for (unsigned i = 0; i < c->count; i++) {
        TileGroup *g = c->groups[i];
        for (int j = 0; j < 13; j++)
            Memory_FreeBlock(g->cells[j]);
        Memory_FreeBlock(g->cells);
        Memory_FreeBlock(g);
    }
    Memory_FreeBlock(c->groups);
    Memory_FreeBlock(c);
    return 1;
}
int Object3d_FreeMatrixTracks(AnimData *c) {
    if (!c)
        return 0;
    for (unsigned i = 0; i < c->count; i++) {
        AnimGroup *g = c->groups[i];
        for (int j = 0; j < 5; j++)
            Memory_FreeBlock(g->anims[j]);
        Memory_FreeBlock(g->anims);
        Memory_FreeBlock(g);
    }
    Memory_FreeBlock(c->groups);
    Memory_FreeBlock(c);
    return 1;
}
int Object3d_FreeTextureTracks(TrackDataA *c) {
    if (!c)
        return 0;
    for (unsigned i = 0; i < c->count; i++)
        Memory_FreeBlock(c->tracks[i]);
    Memory_FreeBlock(c->tracks);
    Memory_FreeBlock(c);
    return 1;
}
int Object3d_FreeVisibilityTracks(TrackDataB *c) {
    if (!c)
        return 0;
    for (unsigned i = 0; i < c->count; i++)
        Memory_FreeBlock(c->tracks[i]);
    Memory_FreeBlock(c->tracks);
    Memory_FreeBlock(c);
    return 1;
}

/* 0200bb5c is selected by the fifth animation field. Its record lacks
 * the third table used by 0200ba00. No EUR effect input sets that field. */
typedef struct {
    int kind;
    unsigned short count, length;
    unsigned x, y;
} Visibility;
TrackDataB *open_visibility(void *data, size_t n) {
    if (!data || ((uintptr_t)data & 3) || n < sizeof(Header) || n > 0x100000)
        return NULL;
    const Header *h = data;
    if (!span(n, h->offset, h->count, sizeof(Visibility), 4))
        return NULL;
    char *p = data;
    const Visibility *r = (const Visibility *)(p + h->offset);
    for (unsigned i = 0; i < h->count; i++)
        if (r[i].kind && (!span(n, r[i].x, r[i].count, 1, 1) || !span(n, r[i].y, r[i].count, 2, 2)))
            return NULL;
    TrackDataB *out = allocate(1, sizeof *out);
    out->count = h->count;
    out->tracks = allocate(out->count, sizeof *out->tracks);
    for (unsigned i = 0; i < h->count; i++) {
        TrackB *t = out->tracks[i] = allocate(1, sizeof *t);
        if (r[i].kind)
            *t = (TrackB){r[i].kind, r[i].count, r[i].length, p + r[i].x,
                          (unsigned short *)(p + r[i].y)};
    }
    return out;
}
