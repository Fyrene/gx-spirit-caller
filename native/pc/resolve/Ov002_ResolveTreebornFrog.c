/* Ov002_ResolveTreebornFrog: C-39 bit-extract + guard. If helper1(self->bit0)
 * is non-zero return 0; else tail func_022287c4(self).
 *
 *     push  {r3, r4, r5, lr}
 *     mov   r5, r0
 *     ldrh  r0, [r5, #0x2]
 *     mov   r4, r1
 *     lsl   r0, r0, #0x1f
 *     lsr   r0, r0, #0x1f        ; bit0
 *     bl    Ov002_CountSpellsAndTraps
 *     cmp   r0, #0x0
 *     movne r0, #0x0
 *     popne {r3, r4, r5, pc}     ; if (!= 0) return 0
 *     mov   r0, r5
 *     mov   r1, r4
 *     bl    Ov002_ResolveReviveSelf
 *     pop   {r3, r4, r5, pc}
 */

typedef unsigned short u16;

struct S02235d40 {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
};

extern int Ov002_CountSpellsAndTraps(int bit);
extern int Ov002_ResolveReviveSelf(struct S02235d40 *self);

int Ov002_ResolveTreebornFrog(struct S02235d40 *self) {
    if (Ov002_CountSpellsAndTraps(self->bit0) != 0) return 0;
    return Ov002_ResolveReviveSelf(self);
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveTreebornFrog)
