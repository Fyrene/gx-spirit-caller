/* Ov002_ResolveReviveGraveTarget: hard-tier forwarder — calls Ov002_TrySummonSingleGraveTarget with
 * the caller's arg, then returns 0. Classic "delegate and report
 * failure/default" shape.
 *
 *     stmdb sp!, {r3, lr}
 *     bl    Ov002_TrySummonSingleGraveTarget
 *     mov   r0, #0x0
 *     ldmia sp!, {r3, pc}
 */

extern int Ov002_TrySummonSingleGraveTarget(void *x);

int Ov002_ResolveReviveGraveTarget(void *x, int unused1) {
    (void)unused1;
    Ov002_TrySummonSingleGraveTarget(x);
    return 0;
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveReviveGraveTarget)
