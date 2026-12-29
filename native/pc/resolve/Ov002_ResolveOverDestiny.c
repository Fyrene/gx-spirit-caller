#include "game/ov002_chain_state.h"
#include "game/ov002_effect.h"
/* Ov002_ResolveOverDestiny: if gOv002_Chain.resolveResult==0x80, call
 * Ov002_GetTargetCopy(arg0,0) then Ov002_FindInGrave(bit0,t); if that's
 * <0 return 0. Otherwise pass the effect to Ov002_ResolveSummonFilteredDeckChoice.
 * Retry 2: use Ov002Self's b0 bitfield for bit0 instead of manual `h&1`
 * (diagnostic showed AND r0,r2,#1 where orig has MOV r0,r2,LSL#31).
 */
#include "../../../src/overlay002/ov002_core.h"

extern int Ov002_FindInGrave(int bit0, int t);
extern int Ov002_ResolveSummonFilteredDeckChoice(void *a);

int Ov002_ResolveOverDestiny(void *arg0) {
    Ov002Effect *self = (Ov002Effect *)arg0;
    int t;
    int v;

    if (gOv002_Chain.resolveResult == 0x80) {
        t = Ov002_GetTargetCopy(arg0, 0);
        v = Ov002_FindInGrave(self->player, t);
        if (v < 0) return 0;
    }
    return Ov002_ResolveSummonFilteredDeckChoice(arg0);
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveOverDestiny)
