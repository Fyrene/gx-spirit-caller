/* Main 02024430..020245e8. Entry ownership follows the command pointer.
 * The work record, range table and counter follow the native pool header. */
#include "card_pool.h"
#include "resources.h"
#include <limits.h>
#include <stddef.h>
#include <string.h>
extern const unsigned char data_020be754[40];
extern int func_02022580(int);
extern void Task_Invoke(void *);
PcObject3dState gObject3dState;
PcCardPool data_0219a8ec;
_Static_assert(offsetof(PcCardObject, state) == 0 && sizeof(PcCardAxis) == 16,
               "script prefix and channels");
_Static_assert(sizeof data_0219a8ec.work == 32 &&
                   offsetof(PcCardPool, counter) == offsetof(PcCardPool, ranges) + 12,
               "pool tail");

int func_02026f78(const int counts[3]) {
    int sum = 0;
    for (int i = 0; i < 3; i++) {
        data_0219a8ec.ranges[i].first = (short)sum;
        data_0219a8ec.ranges[i].count = (short)counts[i];
        sum += data_0219a8ec.ranges[i].count;
        if (!i) {
            gObject3dState.first = data_0219a8ec.ranges[i].first;
            gObject3dState.limit = data_0219a8ec.ranges[i].count;
        }
    }
    return 1;
}

int func_02024430(int count) {
    PcCardPool *pool = &data_0219a8ec;
    if (pool->entries || count <= 0 || (size_t)count > INT_MAX / sizeof(PcCardObject))
        return 0;
    *pool = (PcCardPool){.count = count};
    int bytes = count * sizeof(PcCardObject);
    pool->entries = Task_PostLocked(bytes, _Alignof(PcCardObject), 0);
    memset(pool->entries, 0, bytes);
    pool->work.mode = 5;
    pool->work.width = pool->work.height = 128;
    int counts[3];
    memcpy(counts, data_020be754, sizeof counts);
    func_02026f78(counts);
    return 1;
}

int func_020244e8(void) {
    PcCardPool *pool = &data_0219a8ec;
    if (pool->entries) {
        for (int i = 0; i < pool->count; i++)
            if (pool->entries[i].state.pc)
                func_020245e8(&pool->entries[i]);
        Task_InvokeLocked(pool->entries);
        pool->entries = NULL;
    }
    return 1;
}
int func_0202455c(void) {
    data_0219a8ec.counter = 0;
    return 1;
}
void *func_02024574(const void *commands) {
    PcCardPool *pool = &data_0219a8ec;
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
int func_0200f01c(Context *target) {
    if (!target)
        return 0;
    target->flags = (target->flags & ~0x1e00004u) | 8;
    return 1;
}
int func_02025a10(PcCardObject *object) {
    for (unsigned i = 0; i < 6; i++) {
        PcCardAxis *axis = &object->axes[i];
        if (axis->id >= 0) {
            func_02022580(axis->id);
            axis->id = -1;
            axis->active = 0;
        }
    }
    object->flags &= ~1u;
    return 1;
}
int func_020264f0(PcCardObject *object) {
    if (object->target) {
        func_0200f01c(object->target);
        object->target = NULL;
    }
    if (!(object->borrowed & 1)) {
        /* Only the archive and first two tasks are owned here. */
        for (int i = 0; i < 3; i++) {
            if (object->resources[i])
                Task_Invoke(object->resources[i]);
            object->resources[i] = NULL;
        }
    }
    return func_02025a10(object);
}
int func_020245e8(void *ptr) {
    PcCardObject *object = ptr;
    if (!object->state.pc)
        return 0;
    if (object->flags & 4)
        func_02025a10(object);
    else
        func_020264f0(object);
    object->state.pc = NULL;
    return 1;
}
