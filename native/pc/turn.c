/* Probe order of src/overlay002/func_ov002_021b0930.c. Keep the
 * existing callers until their symbol names have been recovered. */
#include "duel.h"

extern int func_ov002_0229cd54(void);
extern int func_ov002_021ae7a8(void);
extern int func_ov002_021b1254(void);
extern int func_ov002_0226a928(void);
extern int func_ov002_02279b84(void);
extern int func_ov002_021b141c(void);
extern int func_ov002_021e73a4(void);
extern int func_ov002_021b04c8(void);

TurnResult pc_turn_gate(Ov002Duel *duel, int mode, int busy, int owner)
{
    if (mode == 3)
        return func_ov002_0229cd54() ? TURN_COMPLETE : TURN_WAITING;
    if ((duel->linked && busy) || duel->over)
        return TURN_COMPLETE;

    int waiting = func_ov002_021ae7a8() || func_ov002_021b1254()
               || func_ov002_0226a928() || func_ov002_02279b84()
               || func_ov002_021b141c() || func_ov002_021e73a4();
    duel->idle = !waiting;
    if (waiting)
        return TURN_WAITING;
    if (func_ov002_021b04c8())
        return TURN_COMPLETE;
    return owner == 2 ? TURN_REMOTE : TURN_LOCAL;
}
