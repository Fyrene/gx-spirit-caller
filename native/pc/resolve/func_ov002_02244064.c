/* func_ov002_02244064: sub-shape 3 sibling.
 *
 * Same shape + same recipe as Ov002_ResolveSerialSpell but different helper. */
#include "links/dispatch.h"

int func_ov002_02244064(PcTrigger *dst, PcTrigger *src) {
    int r;
    dst->id = src->id;
    r = pc_chain_dispatch(dst, src, 1);
    dst->id = 0x183e;
    return r;
}

#include "adapter.h"
GX_RECORDS(func_ov002_02244064, 1)
