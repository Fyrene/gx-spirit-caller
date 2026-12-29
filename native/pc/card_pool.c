/* Main 02024430..020245e8. Entry ownership follows the command pointer.
 * The work record, range table and counter follow the native pool header. */
#include "card_pool.h"
#include "resources.h"
#include <limits.h>
#include <stddef.h>
#include <string.h>
extern const unsigned char gScriptModelRangeCounts[40];
extern void Memory_Free(void *);
PcObject3dState gObject3dState;
PcCardPool gScriptModelPool;
_Static_assert(offsetof(PcCardObject, state) == 0 && sizeof(PcCardAxis) == 16,
               "script prefix and channels");
_Static_assert(sizeof gScriptModelPool.work == 32 &&
                   offsetof(PcCardPool, counter) == offsetof(PcCardPool, ranges) + 12,
               "pool tail");

int Script_SetModelRanges(const int counts[3]) {
    int sum = 0;
    for (int i = 0; i < 3; i++) {
        gScriptModelPool.ranges[i].first = (short)sum;
        gScriptModelPool.ranges[i].count = (short)counts[i];
        sum += gScriptModelPool.ranges[i].count;
        if (!i) {
            gObject3dState.first = gScriptModelPool.ranges[i].first;
            gObject3dState.limit = gScriptModelPool.ranges[i].count;
        }
    }
    return 1;
}

int Script_InitModelPool(int count) {
    PcCardPool *pool = &gScriptModelPool;
    if (pool->entries || count <= 0 || (size_t)count > INT_MAX / sizeof(PcCardObject))
        return 0;
    *pool = (PcCardPool){.count = count};
    int bytes = count * sizeof(PcCardObject);
    pool->entries = Memory_AllocForGroup(bytes, _Alignof(PcCardObject), 0);
    memset(pool->entries, 0, bytes);
    pool->work.mode = 5;
    pool->work.width = pool->work.height = 128;
    int counts[3];
    memcpy(counts, gScriptModelRangeCounts, sizeof counts);
    Script_SetModelRanges(counts);
    return 1;
}

int Script_FreeModelPool(void) {
    PcCardPool *pool = &gScriptModelPool;
    if (pool->entries) {
        for (int i = 0; i < pool->count; i++)
            if (pool->entries[i].state.pc)
                Script_ReleaseModel(&pool->entries[i]);
        Memory_FreeBlock(pool->entries);
        pool->entries = NULL;
    }
    return 1;
}
int Script_ResetModelDrawCounter(void) {
    gScriptModelPool.counter = 0;
    return 1;
}
void *Script_CreateModel(const void *commands) {
    PcCardPool *pool = &gScriptModelPool;
    if (!pool->entries || !commands)
        return NULL;
    for (int i = 0; i < pool->count; i++) {
        PcCardObject *slot = &pool->entries[i];
        if (slot->state.pc)
            continue;
        *slot = (PcCardObject){0};
        slot->state.pc = (unsigned *)commands;
        return slot;
    }
    return NULL;
}
int Object3d_SetModelReleaseFlags(Context *target) {
    if (!target)
        return 0;
    target->flags &= ~4u;
    target->flags |= 8u;
    target->flags &= ~0x1e00000u;
    return 1;
}
int Script_FreeModelMotions(PcCardObject *object) {
    for (unsigned i = 0; i < 6; i++)
        pc_end_motion(&object->axes[i]);
    object->flags &= ~1u;
    return 1;
}
int Script_FreeModelResources(PcCardObject *object) {
    if (object->target) {
        Object3d_SetModelReleaseFlags(object->target);
        object->target = NULL;
    }
    if (!(object->borrowed & 1)) {
        /* Only the archive and first two tasks are owned here. */
        for (int i = 0; i < 3; i++) {
            if (object->resources[i])
                Memory_Free(object->resources[i]);
            object->resources[i] = NULL;
        }
    }
    return Script_FreeModelMotions(object);
}
int Script_ReleaseModel(void *ptr) {
    PcCardObject *object = ptr;
    if (!object->state.pc)
        return 0;
    if (object->flags & 4)
        Script_FreeModelMotions(object);
    else
        Script_FreeModelResources(object);
    object->state.pc = NULL;
    return 1;
}
