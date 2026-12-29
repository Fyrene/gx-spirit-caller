#include "script_motion.h"
#include <stdlib.h>
#include <string.h>
extern unsigned Script_GetFrame(void);
extern int ScriptObject_ReadOperand(void *, int, int);
extern int Script_AllocMotionSlot(int), Script_FreeMotionSlot(int);
extern int *Script_GetMotionData(int, int *);
extern int pc_store_motion_cursor(int, const void *);
extern int Vector_Interpolate(int, int, int *, int *, int *);
extern int Script_ComputeDampedShake(int, int, int, int *, int *);

void pc_end_motion(PcMotionState *s) {
    if (s->id >= 0) {
        Script_FreeMotionSlot(s->id);
        s->id = -1;
        s->active = 0;
    }
}
static PcMotionVector destination(PcScriptState *base, const unsigned *cmd) {
    int mode = (cmd[0] >> 20) & 15;
    PcMotionVector v;
    v.x = (short)ScriptObject_ReadOperand(base, mode, (unsigned short)cmd[1]) * 16;
    v.y = (short)ScriptObject_ReadOperand(base, mode, cmd[1] >> 16) * 16;
    v.z = (short)ScriptObject_ReadOperand(base, mode, (unsigned short)cmd[2]) * 16;
    return v;
}
/* Two distinct calling conventions in gScriptMotionFunctions. Use actual vector
 * storage for the first and the unused integer parameter for the second. */
static int advance(PcMotionState *s, PcMotionVector *out, PcMotionVector to, int elapsed,
                   int duration) {
    if (elapsed >= duration) {
        if (s->mode == 1)
            to = (PcMotionVector){0};
        s->vector = *out = to;
        pc_end_motion(s);
        return 0;
    }
    if (s->mode == 0)
        Vector_Interpolate(elapsed, duration, s->vector.components, to.components, out->components);
    else if (s->mode == 1)
        Script_ComputeDampedShake(elapsed, duration, 0, to.components, out->components);
    else
        abort();
    return 1;
}
int Script_RunMotionCommand(PcScriptState *base, PcMotionState *s, PcMotionVector *out) {
    int now = Script_GetFrame(), start;
    PcMotionVector to = destination(base, base->pc);
    int duration = (short)*base->pc;
    if (!duration) {
        if (s->active)
            pc_end_motion(s);
        if (s->mode == 1)
            to = (PcMotionVector){0};
        s->vector = *out = to;
        base->pc += 3;
        return 0;
    }
    switch ((*base->pc >> 16) & 15) {
    case 2:
        if (s->active)
            pc_end_motion(s);
        break;
    case 0:
        if (s->active)
            return 1;
        if (s->id < 0)
            s->id = Script_AllocMotionSlot(now);
        if (s->id < 0 || !Script_GetMotionData(s->id, &start))
            abort();
        if (advance(s, out, to, now - start, duration))
            return 1;
        break;
    case 1:
        if (s->active)
            return 1;
        s->id = Script_AllocMotionSlot(now);
        if (s->id < 0 || !pc_store_motion_cursor(s->id, &base->pc))
            abort();
        s->active = 1;
        break;
    default:
        abort();
    }
    base->pc += 3;
    return 0;
}
int Script_UpdateMotion(PcScriptState *base, PcMotionState *s, PcMotionVector *out) {
    int start;
    const unsigned *cmd;
    int *slot = Script_GetMotionData(s->id, &start);
    if (!slot)
        return 0;
    memcpy(&cmd, slot, sizeof cmd);
    int duration = (short)*cmd;
    if (duration >= 0)
        advance(s, out, destination(base, cmd), (int)Script_GetFrame() - start, duration);
    return 1;
}
