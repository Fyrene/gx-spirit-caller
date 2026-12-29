/* Ov002_ChooseCopiedSpellTargets: sub-shape 3 sibling.
 *
 * Same shape + same recipe as Ov002_ResolveSerialSpell but different helper. */
#include "links/dispatch.h"

int Ov002_ChooseCopiedSpellTargets(PcTrigger *dst, PcTrigger *src) {
    int r;
    dst->id = src->id;
    r = pc_chain_dispatch(dst, src, 1);
    dst->id = 0x183e;
    return r;
}

#include "adapter.h"
GX_RECORDS(Ov002_ChooseCopiedSpellTargets, 1)
