/* EUR SpriteList. The output has 128 eight-byte entries. The pending
 * nodes are twelve bytes each and the transfer callback is native. */
#include "sprite_list.h"
#include "resources.h"
#include <stdlib.h>
#include <string.h>
#include <stdatomic.h>
#include "game/scene2d.h"
typedef struct {
    Sprite sprite;
    int16_t next, pad;
} PcSpriteNode;
typedef struct {
    uint32_t output[128][2];
    PcSpriteNode nodes[128];
    uint16_t head;
    int16_t slots[32];
    int kind;
    void (*send)(void *, int, unsigned);
} SpritePool;
_Static_assert(sizeof(PcSpriteNode) == 12 && offsetof(SpritePool, head) == 0xa00 &&
                   offsetof(SpritePool, send) == 0xa48 && sizeof(SpritePool) == 0xa50,
               "sprite list x64");
extern void *gSpriteQueues[2];
void GX_LoadOAM(void *, int, unsigned);
void GXS_LoadOAM(void *, int, unsigned);
static SpritePool *pool(int which) {
    if (which < 1 || which > 2 || !gSpriteQueues[which - 1])
        abort();
    return gSpriteQueues[which - 1];
}
void SpriteList_HideAll(int which) {
    SpritePool *p = pool(which);
    for (int i = 0; i < 128; ++i)
        p->output[i][0] = p->output[i][1] = 0xc0;
}
void SpriteList_Clear(int which) {
    SpritePool *p = pool(which);
    for (int i = 0; i < 32; i++)
        p->slots[i] = -1;
    p->head = 0;
    SpriteList_HideAll(which);
}
void SpriteList_Init(int which) {
    SpritePool *p = pool(which);
    memset(p, 0, sizeof *p);
    SpriteList_Clear(which);
    p->kind = which;
    p->send = which == 1 ? GX_LoadOAM : GXS_LoadOAM;
}
void SpriteList_Create(int flags) {
    for (int i = 0; i < 2; i++)
        if (flags & (1 << i)) {
            if (gSpriteQueues[i])
                abort();
            gSpriteQueues[i] = Memory_AllocForGroup(sizeof(SpritePool), _Alignof(SpritePool), 1);
            SpriteList_Init(i + 1);
        }
}
/* Script option zero takes ownership of both OAM lists. Ov008 already
 * allocated them before opening its background. Only an empty live list
 * can be handed over, and the script teardown frees it once. */
void pc_take_sprite_list(int engine) {
    if (engine != 1 && engine != 2)
        abort();
    SpritePool *p = gSpriteQueues[engine - 1];
    if (!p) {
        SpriteList_Create(engine);
        return;
    }
    if (duel_block_length(p) != sizeof *p || p->kind != engine || p->head)
        abort();
    SpriteList_Init(engine);
}
void SpriteList_Free(int which) {
    if (which != 1 && which != 2)
        return;
    Memory_FreeBlock(gSpriteQueues[which - 1]);
    gSpriteQueues[which - 1] = NULL;
}

/* The last script can close inside ScriptPlayer_Update. A scene that
 * draws its own cells afterwards keeps ownership until its final draw.
 * Script teardown still publishes the cleared OAM before that draw. */
static int scene_owns_lists;
void pc_keep_sprite_lists(void) {
    if (scene_owns_lists || !gSpriteQueues[0] || !gSpriteQueues[1])
        abort();
    scene_owns_lists = 1;
}
void pc_drop_script_lists(void) {
    if (!scene_owns_lists) {
        SpriteList_Free(1);
        SpriteList_Free(2);
    }
}
void pc_release_sprite_lists(void) {
    if (!scene_owns_lists)
        abort();
    scene_owns_lists = 0;
    pc_drop_script_lists();
}
void SpriteList_LinkEntry(int index, int slot, int which) {
    SpritePool *p = pool(which);
    if ((unsigned)index >= 128 || (unsigned)slot >= 32)
        abort();
    p->nodes[index].next = p->slots[slot];
    p->slots[slot] = index;
}
Sprite *SpriteList_Add(int which, int slot) {
    SpritePool *p = pool(which);
    if (p->head >= 128)
        return NULL;
    SpriteList_LinkEntry(p->head, slot, which);
    return &p->nodes[p->head++].sprite;
}
void SpriteList_Send(int which) {
    SpritePool *p = pool(which);
    unsigned count = 0;
    for (int i = 0; i < 32; i++) {
        int idx = p->slots[i];
        while (idx != -1) {
            if ((unsigned)idx >= p->head || count >= 128)
                abort();
            memcpy(p->output[count++], &p->nodes[idx], 6);
            idx = p->nodes[idx].next;
        }
    }
    atomic_thread_fence(memory_order_release);
    p->send(p->output, 0, sizeof p->output);
}

/* SpriteList_GetAffine returns a group of four OAM entries. Sending
 * sprites updates the first six bytes of each, leaving the matrix intact. */
char *SpriteList_GetAffine(int which, int index) {
    if ((unsigned)index >= 32)
        abort();
    return (char *)pool(which)->output + 32 * index;
}
