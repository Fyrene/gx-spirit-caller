/* Ov002_ChooseFieldTargetForOptionTwo: switch-dispatch on u16 field.
 *
 *     push  {r3, lr}
 *     ldrh  r2, [r0, #12]
 *     cmp   r2, #2
 *     bne   .L_else
 *     bl    helper
 *     pop   {r3, pc}
 *   .L_else:
 *     mov   r0, #1
 *     pop   {r3, pc}
 *
 * Brief 241 C-42 sub-shape (cmp-dispatch, hard branch). Recipe gotcha:
 * `if (cond == 2) return h(); return 1;` collapses to `movne/popne`
 * (conditional-exec, 7 insns). Switch+case+default form forces the
 * full `bne` branch — 8 insns matching orig.
 */
struct FuncOv00202242e30Self {
    char pad[12];
    unsigned short f12;
};

extern int Ov002_ChooseFieldTarget(struct FuncOv00202242e30Self *self, void *arg);

int Ov002_ChooseFieldTargetForOptionTwo(struct FuncOv00202242e30Self *self, void *arg) {
    switch (self->f12) {
    case 2:
        return Ov002_ChooseFieldTarget(self, arg);
    default:
        return 1;
    }
}

#include "adapter.h"
GX_RECORDS(Ov002_ChooseFieldTargetForOptionTwo, 0)
