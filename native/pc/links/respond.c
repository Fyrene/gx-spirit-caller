#include "dispatch.h"
#include "game/ov002_selection.h"
_Static_assert(offsetof(LegacyEvents, reactions.running) == 0x688 &&
                   offsetof(LegacyEvents, chain_active) == 0x598 &&
                   offsetof(LegacyEvents, resolving) == 0x5a0,
               "EUR response state");
#include "reply.h"
int Ov002_ResolveChain(void);
int Ov002_BuildChain(void);
int Ov002_RunSummonResponses(void) {
    switch (gOv002_Selection.part1) {
    case 0:
        if (gOv002_Chain.reactions.running != 0)
            return Ov002_RunEventReplies();
        gOv002_Selection.part1++;
        /* fall through */
    case 1:
        if (gOv002_Chain.resolving != 0)
            return Ov002_ResolveChain();
        gOv002_Selection.part1++;
        /* fall through */
    case 2:
        if (gOv002_Chain.chain_active == 0 && gOv002_Chain.primary_count != 0)
            Ov002_StartSummonResponseChain();
        gOv002_Selection.part1++;
        /* fall through */
    case 3:
        if (gOv002_Chain.chain_active != 0)
            return Ov002_BuildChain();
        gOv002_Selection.part1++;
        /* fall through */
    case 4:
        if (gOv002_Chain.resolving != 0)
            return Ov002_ResolveChain();
        gOv002_Selection.part1++;
    }
    return 0;
}
