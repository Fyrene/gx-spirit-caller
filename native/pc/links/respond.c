#include "dispatch.h"
#include "game/ov002_selection.h"
_Static_assert(offsetof(LegacyEvents, reactions.running) == 0x688 &&
                   offsetof(LegacyEvents, chain_active) == 0x598 &&
                   offsetof(LegacyEvents, resolving) == 0x5a0,
               "EUR response state");
int func_ov002_022465d4(void);
int func_ov002_021e4ba8(void);
int func_ov002_021e3dac(void);
int func_ov002_021e7418(void) {
    switch (data_ov002_022cd300.part1) {
    case 0:
        if (data_ov002_022ce288.reactions.running != 0)
            return func_ov002_022465d4();
        data_ov002_022cd300.part1++;
        /* fall through */
    case 1:
        if (data_ov002_022ce288.resolving != 0)
            return func_ov002_021e4ba8();
        data_ov002_022cd300.part1++;
        /* fall through */
    case 2:
        if (data_ov002_022ce288.chain_active == 0 && data_ov002_022ce288.primary_count != 0)
            func_ov002_021e72a8();
        data_ov002_022cd300.part1++;
        /* fall through */
    case 3:
        if (data_ov002_022ce288.chain_active != 0)
            return func_ov002_021e3dac();
        data_ov002_022cd300.part1++;
        /* fall through */
    case 4:
        if (data_ov002_022ce288.resolving != 0)
            return func_ov002_021e4ba8();
        data_ov002_022cd300.part1++;
    }
    return 0;
}
