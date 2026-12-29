/* Ov002_StartDeckSummon: family d1b39ebf — stash two args into a global
 * block, kick a helper with (1, 1, 0), return 1.
 *
 *     push  {r3, lr}
 *     ldr   r1, .L_02259abc      ; .word data_ov002_022d016c
 *     str   r0, [r1, #0xd70]
 *     mov   r0, #0x1
 *     str   r2, [r1, #0xd60]
 *     mov   r1, r0               ; r1 = 1
 *     mov   r2, #0x0
 *     bl    Ov002_StartSelectedSummon  ; (1, 1, 0)
 *     mov   r0, #0x1
 *     pop   {r3, pc}
 */

#include "game/ov002_duel.h"
extern int Ov002_StartSelectedSummon(int a, int b, int c);

int Ov002_StartDeckSummon(int a, int b, int c) {
    (void)b;
    gOv002_Duel.selectedPlayer = a;
    gOv002_Duel.selectedCopy = c;
    Ov002_StartSelectedSummon(1, 1, 0);
    return 1;
}
