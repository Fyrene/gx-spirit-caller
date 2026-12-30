/* Native texture ranges, residency lists and transfer queue. The source
 * and owner are borrowed until the queue drains or 02010a98 cancels them.
 * Main TextureVram_Init and 0200fa90..02010b08. */
#include <nitro/gx.h>
#include <nitro/mi.h>

typedef unsigned int u32;
typedef unsigned short u16;

#include <nitro/gx_load.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "texture_queue.h"
extern void DC_FlushRange(const void *, unsigned);
typedef Dst_0200b250 Query;
typedef DestEntry_0200b2f4 Other;
typedef struct Node Node;
struct Node {
    Node *next, *prev;
    const char *value;
    union {
        struct {
            u32 used : 1, locked : 1, skip : 1, refs : 9, addr : 20;
        };
        u32 key;
    };
    u32 size;
};
typedef struct {
    u32 start, end;
} Range;
typedef struct {
    void *item;
    int kind;
    Context *ctx;
    u32 skip : 1, offset : 22, middle : 6, clear : 1, mode : 1, alloc : 1;
    const char *source;
    u32 size;
} Entry;
typedef struct {
    Node pools[5][64];
    Node *heads[3], *special, *other;
    union {
        struct {
            u32 mode, size, capacity, middle, end, reserved[2], arg, flags, source, length;
        };
        struct {
            u32 count;
            Range ranges[3], palette, compressed;
        };
    };
    Entry entries[256];
    u16 head, tail, countQ;
} State;
typedef State Globals;
State gTextureVram;
/* Uploads into new blocks and in-place palette animation preserve
 * existing addresses. Reset, final release and relocation do not. */
static unsigned generation, reset_id;
unsigned pc_texture_reset_id(void) { return reset_id; }
unsigned pc_texture_generation(void) { return generation; }
_Static_assert(offsetof(State, arg) == offsetof(State, palette) &&
                   offsetof(State, source) == offsetof(State, compressed) &&
                   offsetof(State, size) == offsetof(State, ranges),
               "texture range aliases");
int TextureVram_Init(u16 a, u16 b, u32 size, u32 source, u32 arg) {
    ++reset_id;
    ++generation;
    State *s = &gTextureVram;
    GX_SetBankForTex(a);
    GX_SetBankForTexPltt(b);
    memset(s, 0, sizeof *s);
    s->mode = 1;
    switch (a) {
    case 0:
        s->capacity = 0;
        break;
    case 1:
    case 2:
    case 4:
    case 8:
        s->capacity = 0x20000;
        break;
    case 3:
    case 5:
    case 6:
    case 9:
    case 10:
    case 12:
        s->capacity = 0x40000;
        break;
    case 7:
    case 11:
    case 13:
    case 14:
        s->capacity = 0x60000;
        break;
    case 15:
        s->capacity = 0x80000;
        break;
    }
    switch (b) {
    case 0:
        s->flags = 0;
        break;
    case 0x20:
    case 0x40:
        s->flags = 0x4000;
        break;
    case 0x60:
        s->flags = 0x8000;
        break;
    case 0x10:
        s->flags = 0x10000;
        break;
    case 0x30:
        s->flags = 0x14000;
        break;
    case 0x70:
        s->flags = 0x18000;
        break;
    }
    s->arg = arg;
    if (size != 0) {
        if (s->capacity < 0x40000)
            return 0;
        s->mode = 2;
        if (s->capacity == 0x40000) {
            s->source = source;
            s->length = size;
            s->size = size;
            s->capacity = 0x20000;
            s->middle = 0x20000 + (size >> 1);
            s->end = 0x40000;
        } else if (s->capacity == 0x60000 || s->capacity == 0x80000) {
            u32 end = 0x60000;
            if (s->capacity == 0x80000)
                end = 0x80000;
            s->source = source;
            s->length = size;
            s->size = size;
            s->capacity = 0x20000;
            s->middle = 0x20000 + (size >> 1);
            s->end = end;
        } else
            return 0;
    }
    return 1;
}
Node *TextureVram_InsertByAddress(Node *n, Node *at) {
    Node *cur = at->next;

    if (cur != 0) {
        unsigned int k = n->key >> 12;
        do {
            if (k < (cur->key >> 12)) {
                break;
            }
            at = cur;
            cur = cur->next;
        } while (cur != 0);
    }
    if (at != 0) {
        if (n != at) {
            n->prev = at;
            n->next = at->next;
            at->next = n;
        }
        if (n->next != 0) {
            n->next->prev = n;
        }
        return n;
    }
    return 0;
}
Node *TextureVram_FindReusableTexture(Query *q) {
    State *t = &gTextureVram;
    Node *n;
    unsigned int i;

    if (q->a == 5) {
        for (n = t->special; n != 0; n = n->next) {
            if (n->skip == 0 && n->value == q->w8) {
                return n;
            }
        }
    } else {
        for (i = 0; i < t->count; i++) {
            for (n = t->heads[i]; n != 0; n = n->next) {
                if (n->skip == 0 && n->value == q->w8) {
                    return n;
                }
            }
        }
    }
    return 0;
}
Node *TextureVram_FindReusablePalette(Other *q) {
    Node *n;
    int s;

    for (n = gTextureVram.other; n != 0; n = n->next) {
        s = n->skip;
        if (s == 0) {
            if (n->value == q->f0) {
                return n;
            }
            if (s != 0) {
                if (q->f8 == n->addr) {
                    return n;
                }
            }
        }
    }
    return 0;
}
static inline int findRange(Globals *g, Query *q) {
    u32 i;
    int found = -1;
    for (i = 0; i < g->count; i++) {
        if (q->w18 >= g->ranges[i].start && q->w18 + q->wc <= g->ranges[i].end) {
            found = i;
            break;
        }
    }
    if (found < 0) {
        abort();
    }
    return found;
}
static inline Node *findSlot(Node *pool) {
    int i;
    for (i = 0; i < 64; i++) {
        if (pool[i].used == 0)
            return &pool[i];
    }
    return 0;
}
int TextureVram_AcquireBlock(void *arg, Node *node, int kind, int locked, int skip) {
    if (!arg)
        return 0;
    Query *q = 0;
    Globals *g = &gTextureVram;
    Other *other = 0;
    Node *pool;
    Node **head;
    const char *value;
    u32 addr, size;
    switch (kind) {
    case 0:
        q = arg;
        break;
    case 1:
        other = arg;
        break;
    default:
        return 0;
    }
    if (node != 0) {
        if (q != 0)
            q->w18 = node->addr;
        else
            other->f8 = node->addr;
    } else {
        if (q != 0) {
            if (q->a == 5) {
                pool = g->pools[3];
                head = &g->special;
            } else {
                int found = findRange(g, q);
                pool = g->pools[found];
                head = &g->heads[found];
            }
            value = q->w8;
            addr = q->w18;
            size = q->wc;
        } else {
            size = other->f4;
            value = other->f0;
            addr = other->f8;
            pool = g->pools[4];
            head = &g->other;
            if (size < 16)
                size = 16;
        }
        node = findSlot(pool);
        if (node == 0)
            return 0;
        memset(node, 0, sizeof *node);
        node->value = value;
        node->used = 1;
        node->addr = addr;
        node->size = size;
        node->locked = locked;
        node->skip = skip;
        if (*head == 0)
            *head = node;
        if (node->addr < (*head)->addr) {
            (*head)->prev = node;
            node->next = *head;
            *head = node;
        } else
            TextureVram_InsertByAddress(node, *head);
    }
    node->refs++;
    return 1;
}

unsigned int TextureVram_FindTextureSpace(Query *q) {
    Globals *g = &gTextureVram;
    Node *node;
    Node *next;
    unsigned int start;
    unsigned int i;
    if (q->a == 5) {
        node = g->special;
        if (node == 0) {
            start = g->compressed.start;
            if (q->wc <= g->compressed.end - start)
                return start;
            return 0x80000;
        }
        start = g->compressed.start;
        if (q->wc <= node->addr - start)
            return start;
        {
            next = node->next;
            while (next != 0) {
                start = node->addr + node->size;
                if (q->wc <= next->addr - start)
                    return start;
                node = next;
                next = next->next;
            }
        }
        start = node->addr + node->size;
        if (q->wc <= g->compressed.end - start)
            return start;
    } else {
        for (i = 0; i < g->count; i++) {
            node = g->heads[i];

            if (node == 0) {
                start = g->ranges[i].start;
                if (q->wc <= g->ranges[i].end - start)
                    return start;
            } else {
                start = g->ranges[i].start;
                if (q->wc <= node->addr - start)
                    return start;
                {
                    next = node->next;
                    while (next != 0) {
                        start = node->addr + node->size;
                        if (q->wc <= next->addr - start)
                            return start;
                        node = next;
                        next = next->next;
                    }
                }
                start = node->addr + node->size;
                if (q->wc <= g->ranges[i].end - start)
                    return start;
            }
        }
    }
    return 0x80000;
}

unsigned int TextureVram_FindPaletteSpace(Other *q) {
    Globals *g;
    Node *node;
    Node *next;
    unsigned int start;
    unsigned int size;
    node = gTextureVram.other;
    g = &gTextureVram;
    if (node == 0)
        return g->palette.start;
    start = g->palette.start;
    size = q->f4;
    if (size <= node->addr - start)
        goto found;
    next = node->next;
    while (next != 0) {
        start = node->addr + node->size;
        if (size <= next->addr - start)
            goto found;
        node = next;
        next = next->next;
    }
    start = node->addr + node->size;
    if (size > g->palette.end - start)
        return 0x80000;
found:
    if (start & 0xf)
        start = (start + 0xe) & ~0xf;
    return start;
}

int TextureVram_QueueUpload(void *item, Context *arg, int kind, int flag) {
    Entry *entry = &gTextureVram.entries[gTextureVram.tail];
    Query *q = 0;
    Globals *g = &gTextureVram;
    u32 size;
    if (!item || !arg || (unsigned)kind > 1)
        return 0;
    unsigned length = kind ? ((Other *)item)->f4 : ((Query *)item)->wc;
    if (length > 0x80000)
        return 0;
    unsigned chunks = (length + 0x3fff) / 0x4000;
    if (!chunks)
        chunks = 1;
    if (!kind && ((Query *)item)->a == 5)
        chunks++;
    if (chunks + g->countQ >= 256 || (!flag && chunks + arg->refs > 31))
        return 0;
    memset(entry, 0, sizeof(Entry));
    if (gTextureVram.countQ >= 256)
        return 0;
    entry->item = item;
    entry->kind = kind;
    entry->ctx = arg;
    entry->skip = flag;
    entry->alloc = 1;
    if (entry->skip == 0) {
        arg->active = 1;
        arg->refs++;
    }
    switch (entry->kind) {
    case 0:
        q = entry->item;
        entry->source = q->w8;
        entry->size = q->wc;
        entry->clear = 1;
        if (q->a == 5)
            entry->clear = 0;
        break;
    case 1: {
        Other *p = entry->item;
        entry->source = p->f0;
        entry->size = p->f4;
        entry->clear = 1;
    } break;
    default:
        return 0;
    }
    g->tail++;
    g->countQ++;
    if (g->tail >= 256)
        g->tail = 0;
    size = entry->size;
    if (size > 0x4000) {
        const char *start = entry->source;
        int remain = size - 0x4000;
        u32 offset = 0x4000;
        entry->alloc = 0;
        entry->size = 0x4000;
        entry->offset = 0;
        entry->clear = 0;
        while (remain != 0) {
            Entry *next = &g->entries[g->tail];
            memset(next, 0, sizeof(Entry));
            *next = *entry;
            next->size = remain;
            next->offset = offset;
            next->clear = 1;
            next->source = start + offset;
            if (entry->kind == 0 && q->a == 5)
                next->clear = 0;
            if (next->size > 0x4000) {
                next->size = 0x4000;
                next->clear = 0;
            }
            remain -= 0x4000;
            offset += 0x4000;
            if (remain <= 0) {
                remain = 0;
                next->alloc = 1;
                if (entry->kind == 0 && q->a == 5)
                    next->alloc = 0;
            }
            if (entry->skip == 0) {
                arg->active = 1;
                arg->refs++;
            }
            g->countQ++;
            g->tail++;
            if (g->tail >= 256)
                g->tail = 0;
        }
    }
    if (entry->kind == 0 && q->a == 5) {
        Entry *next = &g->entries[g->tail];
        memset(next, 0, sizeof(Entry));
        *next = *entry;
        next->mode = 1;
        entry->alloc = 0;
        next->source = q->w10;
        next->size = q->w14;
        next->clear = 1;
        next->alloc = 1;
        if (next->skip == 0) {
            arg->active = 1;
            arg->refs++;
        }
        g->tail++;
        g->countQ++;
        if (g->tail >= 256)
            g->tail = 0;
    }
    return 1;
}
int Object3d_PrepareTextures(Context *arg) {
    int i;
    Query *item;
    if (!arg || (unsigned)arg->model.f24 > 32 || (unsigned)arg->model.f28 > 32)
        return 0;
    item = arg->model.f18;
    if (item == 0)
        return 0;
    for (i = 0; i < arg->model.f24; i++, item++) {
        if (item->w8 != 0 && !(arg->mask & (1u << i))) {
            Node *n = TextureVram_FindReusableTexture(item);
            if (n != 0) {
                if (!TextureVram_AcquireBlock(item, n, 0, 0, 0))
                    return 0;
            } else {
                if (!TextureVram_QueueUpload(item, arg, 0, 0))
                    return 0;
            }
        }
    }
    {
        Other *item2 = arg->model.f1c;
        if (item2 != 0) {
            int j;
            for (j = 0; j < arg->model.f28; j++, item2++) {
                if (item2->f0 != 0 && !(arg->mask2 & (1u << j))) {
                    Node *n = TextureVram_FindReusablePalette(item2);
                    if (n != 0) {
                        if (!TextureVram_AcquireBlock(item2, n, 1, 0, 0))
                            return 0;
                    } else {
                        if (!TextureVram_QueueUpload(item2, arg, 1, 0))
                            return 0;
                    }
                }
            }
        }
    }
    return 1;
}

int TextureVram_CancelObjectUploads(Context *key) {
    Globals *g = &gTextureVram;
    u16 i = gTextureVram.head;

    if (i != gTextureVram.tail) {
        do {
            Entry *e = &g->entries[i];
            if (e->ctx == key) {
                e->ctx = 0;
            }
            i++;
            if (i >= 0x100) {
                i = 0;
            }
        } while (i != g->tail);
    }
    return 1;
}
int pc_process_upload(unsigned *bytes) {
    Globals *g = &gTextureVram;
    Entry *e;
    if (gTextureVram.countQ == 0)
        return 0;
    if (g->tail == g->head)
        return 0;
    e = &g->entries[g->head];
    if (e->ctx != 0) {
        switch (e->kind) {
        case 0: {
            Query *item = e->item;
            if (!e->skip) {
                Node *n = TextureVram_FindReusableTexture((Query *)item);
                if (n != 0) {
                    if (e->alloc) {
                        if (!TextureVram_AcquireBlock(item, (Node *)n, 0, 0, 0))
                            return 0;
                    }
                    break;
                } else {
                    u32 addr;
                    Context *ctx = e->ctx;
                    if (ctx->cached && ctx->index == item - ((Query *)ctx->model.f18)) {
                        addr = ctx->addr;
                        if (e->clear)
                            ctx->cached = 0;
                    } else
                        addr = TextureVram_FindTextureSpace((Query *)item);
                    if (addr == 0x80000) {
                        abort();
                    }
                    item->w18 = addr;
                    if (e->alloc) {
                        if (!TextureVram_AcquireBlock(item, 0, 0, 0, 0))
                            return 0;
                    }
                }
            }
            if (bytes)
                *bytes += e->size;
            DC_FlushRange(e->source, e->size);
            GX_BeginLoadTex();
            if (e->mode) {
                if (item->w18 < 0x20000)
                    GX_LoadTex(e->source, (item->w18 >> 1) + 0x20000, e->size);
                else
                    GX_LoadTex(e->source, ((item->w18 - 0x40000) >> 1) + 0x30000, e->size);
            } else
                GX_LoadTex(e->source, item->w18 + e->offset, e->size);
            GX_EndLoadTex();
            break;
        }
        case 1: {
            Other *item = e->item;
            if (!e->skip) {
                Node *n = TextureVram_FindReusablePalette(item);
                if (n != 0) {
                    if (e->alloc) {
                        if (!TextureVram_AcquireBlock(item, (Node *)n, 1, 0, 0))
                            return 0;
                    }
                    break;
                } else {
                    u32 addr;
                    Context *ctx = e->ctx;
                    if (ctx->cached2 && ctx->index2 == item - ((Other *)ctx->model.f1c)) {
                        addr = ctx->addr2;
                        if (e->clear)
                            ctx->cached2 = 0;
                    } else
                        addr = TextureVram_FindPaletteSpace(item);
                    if (addr == 0x80000) {
                        abort();
                    }
                    item->f8 = addr;
                    if (e->alloc) {
                        if (!TextureVram_AcquireBlock(item, 0, 1, 0, 0))
                            return 0;
                    }
                }
            }
            if (bytes)
                *bytes += e->size;
            DC_FlushRange(e->source, e->size);
            GX_BeginLoadTexPltt();
            GX_LoadTexPltt(e->source, item->f8 + e->offset, e->size);
            GX_EndLoadTexPltt();
            break;
        }
        default:
            return 0;
        }
    }
    g->countQ--;
    if (e->ctx != 0) {
        e->ctx->refs--;
        if (e->ctx->refs == 0)
            e->ctx->active = 0;
    }
    g->head++;
    if (g->head >= 0x100)
        g->head = 0;
    return 1;
}
int TextureVram_ProcessUpload(void) { return pc_process_upload(NULL); }
Node *TextureVram_FindTextureBySource(Query *q) {
    State *t = &gTextureVram;
    Node *n;
    unsigned int i;

    if (q->a == 5) {
        for (n = t->special; n != 0; n = n->next) {
            if (n->value == q->w8) {
                return n;
            }
        }
    } else {
        for (i = 0; i < t->count; i++) {
            for (n = t->heads[i]; n != 0; n = n->next) {
                if (n->value == q->w8) {
                    return n;
                }
            }
        }
    }
    return 0;
}
Node *TextureVram_FindPaletteBySource(Other *arg) {
    Node *n = gTextureVram.other;
    if (n != 0) {
        const char *k = arg->f0;
        do {
            if (n->value == k)
                return n;
            n = n->next;
        } while (n != 0);
    }
    return 0;
}
static int texture_unlink(Node *node) {
    ++generation;
    Node *next = node->prev;
    Node *prev = node->next;
    if (next)
        next->next = prev;
    if (prev)
        prev->prev = next;
    return 0;
}
int TextureVram_ReleaseBlock(void *arg, Node *node, int kind) {
    Globals *g = &gTextureVram;
    Node **head;
    if (!arg || !node || (unsigned)kind > 1)
        return 0;
    if (node->refs)
        node->refs--;
    if (node->refs || node->locked)
        return 1;
    if (kind == 0) {
        Query *q = arg;
        head = q->a == 5 ? &g->special : &g->heads[findRange(g, q)];
    } else
        head = &g->other;
    if (*head == node)
        *head = (Node *)node->next;
    texture_unlink(node);
    memset(node, 0, sizeof *node);
    return 1;
}

int Object3d_ReleaseTextures(Context *arg0) {
    if (!arg0 || (unsigned)arg0->model.f24 > 32 || (unsigned)arg0->model.f28 > 32)
        return 0;

    if (arg0->model.f18 != 0) {
        int i = 0;
        if (arg0->model.f24 > 0) {
            Query *item = arg0->model.f18;
            do {
                if (item->w8 != 0 && !(arg0->mask & (1u << i))) {
                    Node *result = TextureVram_FindTextureBySource(item);
                    if (result != 0) {
                        TextureVram_ReleaseBlock(item, result, 0);
                    }
                }
                i++;
                item++;
            } while (i < arg0->model.f24);
        }
    }

    if (arg0->model.f1c != 0) {
        Other *item = arg0->model.f1c;
        int j = 0;
        if (arg0->model.f28 > 0) {
            do {
                if (item->f0 != 0 && !(arg0->mask2 & (1u << j))) {
                    Node *result = TextureVram_FindPaletteBySource(item);
                    if (result != 0) {
                        TextureVram_ReleaseBlock(item, result, 1);
                    }
                }
                j++;
                item++;
            } while (j < arg0->model.f28);
        }
    }

    return 1;
}

#include "card_pool.h"
#include "game/scene2d.h"
/* 0200fc78/0200fdc0 search by old VRAM address, unlike the normal
 * source-key lookup. Preserve the typed host list after an address move. */
static Node **by_address(unsigned addr, int palette, int compressed) {
    State *s = &gTextureVram;
    for (unsigned i = 0; i < (palette || compressed ? 1 : s->count); i++) {
        Node **head = palette ? &s->other : compressed ? &s->special : s->heads + i;
        for (Node *n = *head; n; n = n->next)
            if (n->addr == addr)
                return head;
    }
    abort();
}
static void relocate(unsigned prior, unsigned key, int palette, int compressed) {
    Node **head = by_address(prior, palette, compressed);
    Node *n = *head;
    while (n->addr != prior)
        n = n->next;
    n->addr = key;
    if (n == *head)
        *head = n->next;
    texture_unlink(n);
    if (!*head || key < (*head)->addr) {
        n->prev = NULL;
        n->next = *head;
        if (*head)
            (*head)->prev = n;
        *head = n;
    } else
        TextureVram_InsertByAddress(n, *head);
}
static Context *ready(int kind) {
    if (!gObject3dState.objects)
        return NULL;
    for (int i = 0; i < gObject3dState.count; i++) {
        Context *t = gObject3dState.objects + i;
        if (!t->parent && !t->active && t->on && t->live &&
            (kind == 0   ? t->cached
             : kind == 1 ? t->cached2
                         : t->armed))
            return t;
    }
    return NULL;
}
int Object3d_MovePendingTexture(void) {
    Context *t = ready(0);
    if (!t)
        return 0;
    Query *q = (Query *)t->model.f18 + t->index;
    DC_FlushRange(q->w8, q->wc);
    GX_BeginLoadTex();
    GX_LoadTex(q->w8, t->addr, q->wc);
    if (q->a == 5)
        GX_LoadTex(q->w10, (t->addr >> 1) + 0x20000, q->w14);
    GX_EndLoadTex();
    relocate(q->w18, t->addr, 0, q->a == 5);
    q->w18 = t->addr;
    t->cached = 0;
    return 1;
}
static int upload_palette(int move) {
    Context *t = ready(move ? 1 : 2);
    if (!t)
        return 0;
    Other *q = (Other *)t->model.f1c + (move ? t->index2 : t->reserved278);
    DC_FlushRange(q->f0, q->f4);
    GX_BeginLoadTexPltt();
    GX_LoadTexPltt(q->f0, move ? t->addr2 : q->f8, q->f4);
    GX_EndLoadTexPltt();
    if (move) {
        relocate(q->f8, t->addr2, 1, 0);
        q->f8 = t->addr2;
        t->cached2 = 0;
    } else
        t->armed = 0;
    return 1;
}
int Object3d_MovePendingPalette(void) { return upload_palette(1); }
int Object3d_UploadAdjustedPalette(void) { return upload_palette(0); }
/* Main_RunLoop, gMainThread.f328 aliases the shared dirty word. */
void pc_move_resident_textures(void) {
    unsigned pending;
    memcpy(&pending, &gSharedState.vramMovesPending, sizeof pending);
    if (pending) {
        while (Object3d_MovePendingTexture() || Object3d_MovePendingPalette()) {
        }
        memset(&gSharedState.vramMovesPending, 0, sizeof pending);
    }
}
unsigned pc_pending_uploads(void) { return gTextureVram.countQ; }
