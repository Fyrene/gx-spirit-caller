#include "request.h"
/* Ov002_FilterOtherHandCard: guarded constant-return. Combined-AND form lets
 * mwcc use a single branchy first cmp + share the trailing `mov #0; bx lr`
 * with the fall-through.
 *
 *     ldr   r2, .L_0226baf4
 *     ldr   r2, [r2, #0xd94]
 *     cmp   r0, r2
 *     beq   .L_0226baec
 *     cmp   r1, #0xb
 *     moveq r0, #0x800
 *     bxeq  lr
 *  .L_0226baec:
 *     mov   r0, #0x0
 *     bx    lr
 */
#include "game/ov002_duel.h"

int Ov002_FilterOtherHandCard(int a, int b, int index) {
    (void)index;
    if (a != gOv002_Duel.requestPlayer && b == 0xb)
        return 0x800;
    return 0;
}
