#include <stddef.h>
/* EUR 022bdb44. Check the native script reference, never the alignment
 * gap after the status flags. Close callbacks can already have cleared it. */
#include "script_player.h"
#include "board_message.h"

int Script_IsOpen(const PcScriptSlot *slot)
{
    return slot->script != NULL;
}

void pc_collect_effects(BoardEffect slots[16])
{
    for (int i=0; i<16; ++i) {
        if (slots[i].script && !Script_IsOpen(slots[i].script))
            slots[i] = (BoardEffect){0};
    }
}
