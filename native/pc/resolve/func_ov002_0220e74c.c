/* Ov002_ResolveDestroyTarget: hard-tier forwarder — calls Ov002_TryDestroyFirstTarget with
 * the caller's arg, then returns 0. Classic "delegate and report
 * failure/default" shape.
 *
 *     stmdb sp!, {r3, lr}
 *     bl    Ov002_TryDestroyFirstTarget
 *     mov   r0, #0x0
 *     ldmia sp!, {r3, pc}
 */

extern int Ov002_TryDestroyFirstTarget(void *x);

int Ov002_ResolveDestroyTarget(void *x, int unused1) {
    (void)unused1;
    Ov002_TryDestroyFirstTarget(x);
    return 0;
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveDestroyTarget)
